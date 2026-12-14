#include "KOReaderAutoSync.h"

#include <FsHelpers.h>
#include <GfxRenderer.h>
#include <HalGPIO.h>
#include <Logging.h>
#include <WiFi.h>

#include <memory>
#include <optional>

#include "CrossPointSettings.h"
#include "CrossPointState.h"
#include "Epub.h"
#include "KOReaderCredentialStore.h"
#include "KOReaderDocumentId.h"
#include "KOReaderSyncClient.h"
#include "ProgressMapper.h"
#include "RecentBooksStore.h"
#include "SyncFraction.h"
#include "WifiCredentialStore.h"
#include "activities/reader/EpubReaderUtils.h"

namespace KOReaderAutoSync {

namespace {
std::string pendingPath, pendingText;
int pendingSpine = -1;
float pendingFraction = 0;
std::string receivedCache;
int receivedSpine = -1;
int receivedPage = -1;

// Direct connect to the last-known network, no scan -- a scan alone can cost several seconds,
// which this path can't afford. Bounded and abortable so a sleep transition or a book-open can
// never be stuck waiting on a network that isn't there.
constexpr unsigned long WIFI_CONNECT_TIMEOUT_MS = 3500;
// On sleep the display has already refreshed. Allow extra time for DHCP here only.
constexpr unsigned long SLEEP_CONNECT_TIMEOUT_MS = 7000;
bool cancelled = false;

// Keep the outcome across deep sleep without writing to the card or storing any identifiers.
enum class Push { Unknown, Disabled, OutsideReader, NoBook, NoConfig, Unchanged, NoHash, Wifi, Cancelled,
                  Fetch, Cache, NoProgress, NotAhead, Upload, Sent };
RTC_DATA_ATTR Push lastPush = Push::Unknown;
RTC_DATA_ATTR int lastHttp = 0;

const char* reason(Push code) {
  switch (code) {
    case Push::Disabled: return "disabled";
    case Push::OutsideReader: return "outside_reader";
    case Push::NoBook: return "no_epub";
    case Push::NoConfig: return "no_config";
    case Push::Unchanged: return "received_page";
    case Push::NoHash: return "no_hash";
    case Push::Wifi: return "wifi_timeout";
    case Push::Cancelled: return "cancelled";
    case Push::Fetch: return "fetch_failed";
    case Push::Cache: return "cache_failed";
    case Push::NoProgress: return "no_progress";
    case Push::NotAhead: return "not_ahead";
    case Push::Upload: return "upload_failed";
    case Push::Sent: return "sent";
    default: return "unknown";
  }
}

void finishPush(Push code, int http = 0) {
  lastPush = code;
  lastHttp = http;
  LOG_INF("KOAuto", "Push result=%s http=%d", reason(code), http);
}

bool userRequestedAbort() {
  gpio.update();
  if (gpio.wasAnyPressed()) cancelled = true;
  return cancelled;
}

// Returns true once actually connected. Callers only reach here after confirming a saved
// credential exists, so a false return here always means "attempted and failed/timed out/aborted"
// -- never "never tried."
bool connectToSavedWifi(unsigned long timeout = WIFI_CONNECT_TIMEOUT_MS) {
  cancelled = false;
  if (WIFI_STORE.getCredentialCount() == 0) return false;

  std::optional<WifiCredential> cred;
  const std::string lastSsid = WIFI_STORE.getLastConnectedSsid();
  if (!lastSsid.empty()) {
    cred = WIFI_STORE.findCredential(lastSsid);
  }
  if (!cred) {
    cred = WIFI_STORE.getCredentialAt(0);
  }
  if (!cred) return false;

  WiFi.mode(WIFI_STA);
  if (cred->password.empty()) {
    WiFi.begin(cred->ssid.c_str());
  } else {
    WiFi.begin(cred->ssid.c_str(), cred->password.c_str());
  }

  const unsigned long started = millis();
  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - started >= timeout || userRequestedAbort()) {
      LOG_DBG("KOAuto", "WiFi connect timed out or aborted");
      return false;
    }
    delay(50);
  }
  return true;
}

void disconnectWifi() {
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
}

// buildIfMissing=true: a book being pulled for the first time on this device has no book.bin cache
// yet, and a real spine build is the only way calculateProgress()/ProgressMapper get usable spine
// sizes (loadMetadataOnly() explicitly skips spine entries -- see Epub::loadMetadataOnly()). A book
// being pushed always already has one, from the reading session that just ended.
bool loadEpubForSync(Epub& epub, bool buildIfMissing) {
  if (buildIfMissing) epub.setupCacheDir();
  return epub.load(buildIfMissing, /*skipLoadingCss=*/true);
}

std::string computeDocumentHash(const std::string& path) {
  return KOREADER_STORE.getMatchMethod() == DocumentMatchMethod::FILENAME
             ? KOReaderDocumentId::calculateFromFilename(path)
             : KOReaderDocumentId::calculate(path);
}

}  // namespace

void rememberReceivedPage(const std::string& cachePath, int spine, int page) {
  receivedCache = cachePath;
  receivedSpine = spine;
  receivedPage = page;
}

void printStatus() {
  const auto& books = RECENT_BOOKS.getBooks();
  const auto& path = APP_STATE.openEpubPath.empty() && !books.empty() ? books.front().path : APP_STATE.openEpubPath;
  int spine = -1, page = -1, count = 0;
  if (FsHelpers::hasEpubExtension(path)) {
    const Epub book(path, "/.crosspoint");
    EpubReaderUtils::loadProgress(book.getCachePath(), spine, page, count);
  }
  LOG_INF("KOAuto", "Sync config auto=%d wifi=%d account=%d binary=%d name=%s",
          KOREADER_STORE.getAutoSyncEnabled(), WIFI_STORE.getCredentialCount() > 0, KOREADER_STORE.hasCredentials(),
          KOREADER_STORE.getMatchMethod() != DocumentMatchMethod::FILENAME,
          SETTINGS.getEffectiveDeviceName() == "CrossZBink X4" ? "CrossZBink_X4" : "other");
  LOG_INF("KOAuto", "Sync local spine=%d page=%d count=%d last=%s http=%d", spine, page, count, reason(lastPush),
          lastHttp);
}

void pushOnSleep() {
  if (!KOREADER_STORE.getAutoSyncEnabled()) {
    LOG_DBG("KOAuto", "Push: gated out -- auto-sync disabled in settings");
    return finishPush(Push::Disabled);
  }
  if (!APP_STATE.lastSleepFromReader) {
    LOG_DBG("KOAuto", "Push: gated out -- last sleep wasn't from the reader");
    return finishPush(Push::OutsideReader);
  }
  const std::string& epubPath = APP_STATE.openEpubPath;
  if (epubPath.empty() || !FsHelpers::hasEpubExtension(epubPath)) {
    LOG_DBG("KOAuto", "Push: gated out -- no open EPUB (path='%s')", epubPath.c_str());
    return finishPush(Push::NoBook);
  }
  if (WIFI_STORE.getCredentialCount() == 0 || !KOREADER_STORE.hasCredentials()) {
    LOG_DBG("KOAuto", "Push: gated out -- %zu saved WiFi network(s), KOReader credentials %s",
            WIFI_STORE.getCredentialCount(), KOREADER_STORE.hasCredentials() ? "present" : "MISSING");
    return finishPush(Push::NoConfig);
  }

  // Don't echo a freshly downloaded location back as new reading progress
  // merely because the local page boundary rounded forward.
  if (!receivedCache.empty()) {
    const Epub book(epubPath, "/.crosspoint");
    int spine = 0, page = 0, count = 0;
    if (book.getCachePath() == receivedCache &&
        EpubReaderUtils::loadProgress(receivedCache, spine, page, count) &&
        spine == receivedSpine && page == receivedPage) {
      return finishPush(Push::Unchanged);
    }
  }

  // Logged unconditionally, before any network attempt: this is the value most likely to explain
  // a silent cross-device mismatch (BINARY requires byte-identical files; a different match method
  // or a same-titled-but-not-identical file on each device produces two different hashes, so each
  // device's GET/PUT silently talks to a different server-side document with no error anywhere).
  const auto matchMethod = KOREADER_STORE.getMatchMethod();
  const std::string hash = computeDocumentHash(epubPath);
  LOG_DBG("KOAuto", "Push: doc='%s' match=%s hash=%s", epubPath.c_str(),
          matchMethod == DocumentMatchMethod::FILENAME ? "filename" : "binary",
          hash.empty() ? "(empty)" : hash.c_str());
  if (hash.empty()) {
    LOG_DBG("KOAuto", "Push: gated out -- empty document hash");
    return finishPush(Push::NoHash);
  }

  if (!connectToSavedWifi(SLEEP_CONNECT_TIMEOUT_MS)) {
    LOG_DBG("KOAuto", "Push: WiFi connect failed or timed out, giving up");
    return finishPush(cancelled ? Push::Cancelled : Push::Wifi);
  }
  LOG_DBG("KOAuto", "Push: WiFi connected (%s)", WiFi.SSID().c_str());

  KOReaderProgress remote{};
  const auto getResult = KOReaderSyncClient::getProgress(hash, remote, userRequestedAbort);
  LOG_DBG("KOAuto", "Push: remote fetch -> %s (http=%d)", KOReaderSyncClient::errorString(getResult),
          KOReaderSyncClient::lastHttpCode);
  if (getResult != KOReaderSyncClient::OK && getResult != KOReaderSyncClient::NOT_FOUND) {
    LOG_DBG("KOAuto", "Push: remote fetch failed (%d), giving up", getResult);
    disconnectWifi();
    return finishPush(cancelled ? Push::Cancelled : Push::Fetch, KOReaderSyncClient::lastHttpCode);
  }

  // The book was just being read, so it was already fully loaded this session -- buildIfMissing
  // is false here, not true: if this unexpectedly can't load from cache, something is wrong
  // enough that guessing a position is worse than skipping the push.
  auto epub = std::make_shared<Epub>(epubPath, "/.crosspoint");
  if (!loadEpubForSync(*epub, /*buildIfMissing=*/false)) {
    LOG_DBG("KOAuto", "Push: could not load epub from cache, skipping");
    disconnectWifi();
    return finishPush(Push::Cache);
  }

  int spineIndex = 0;
  int pageNumber = 0;
  int pageCount = 0;
  const bool hadLocal = EpubReaderUtils::loadProgress(epub->getCachePath(), spineIndex, pageNumber, pageCount);
  const float chapterProgress = syncChapterFraction(pageNumber, pageCount);
  const float localPercentage = hadLocal ? epub->calculateProgress(spineIndex, chapterProgress) : 0.0f;

  LOG_INF("KOAuto", "Push: local=%.4f%% (hadLocal=%d spine=%d page=%d/%d) remote=%s%.4f%%", localPercentage * 100,
          hadLocal, spineIndex, pageNumber, pageCount,
          getResult == KOReaderSyncClient::NOT_FOUND ? "none-found " : "", remote.percentage * 100);

  // Furthest-wins: only push when local is genuinely ahead. getResult == NOT_FOUND means there's
  // nothing to compare against, so any real local progress is worth uploading.
  if (getResult == KOReaderSyncClient::OK && remote.percentage >= localPercentage) {
    LOG_DBG("KOAuto", "Push: remote (%.4f) already >= local (%.4f), nothing to do", remote.percentage,
            localPercentage);
    disconnectWifi();
    return finishPush(Push::NotAhead, KOReaderSyncClient::lastHttpCode);
  }
  if (!hadLocal) {
    LOG_DBG("KOAuto", "Push: no local progress saved yet, nothing to push");
    disconnectWifi();
    return finishPush(Push::NoProgress);
  }
  LOG_DBG("KOAuto", "Push: local is ahead, uploading");

  const SavedProgressPosition saved = ProgressMapper::toSavedProgress(epub, CrossPointPosition{
                                                                                 spineIndex,
                                                                                 pageNumber,
                                                                                 pageCount,
                                                                             });

  KOReaderProgress toPush;
  toPush.document = hash;
  toPush.progress = saved.xpath;
  toPush.percentage = saved.percentage;
  toPush.device = SETTINGS.getEffectiveDeviceName();

  LOG_DBG("KOAuto", "Push: sending document=%s device=%s percentage=%.4f xpath=%s", toPush.document.c_str(),
          toPush.device.c_str(), toPush.percentage, toPush.progress.c_str());

  const auto putResult = KOReaderSyncClient::updateProgress(toPush, userRequestedAbort);
  finishPush(putResult == KOReaderSyncClient::OK ? Push::Sent : (cancelled ? Push::Cancelled : Push::Upload),
             KOReaderSyncClient::lastHttpCode);
  LOG_DBG("KOAuto", "Push result: %s (http=%d, local=%.4f)", KOReaderSyncClient::errorString(putResult),
          KOReaderSyncClient::lastHttpCode, localPercentage);
  disconnectWifi();
}

std::string takeTextHint(const std::string& path, int spine, float& fraction) {
  std::string hint;
  if (path == pendingPath && spine == pendingSpine) {
    fraction = pendingFraction;
    hint.swap(pendingText);
  }
  pendingPath.clear();
  pendingText.clear();
  return hint;
}

void pullFurthestOnOpen(const std::string& epubPath, GfxRenderer& renderer) {
  pendingText.clear();
  pendingPath.clear();
  receivedCache.clear();
  if (!KOREADER_STORE.getAutoSyncEnabled()) {
    LOG_DBG("KOAuto", "Pull: gated out -- auto-sync disabled in settings");
    return;
  }
  if (epubPath.empty() || !FsHelpers::hasEpubExtension(epubPath)) {
    LOG_DBG("KOAuto", "Pull: gated out -- not an EPUB (path='%s')", epubPath.c_str());
    return;
  }
  if (WIFI_STORE.getCredentialCount() == 0 || !KOREADER_STORE.hasCredentials()) {
    LOG_DBG("KOAuto", "Pull: gated out -- %zu saved WiFi network(s), KOReader credentials %s",
            WIFI_STORE.getCredentialCount(), KOREADER_STORE.hasCredentials() ? "present" : "MISSING");
    return;
  }

  // See pushOnSleep()'s comment: this is the value most likely to explain a silent cross-device
  // mismatch. Compare this line's hash/match against the OTHER device's push-side log line for the
  // same book -- if they differ, that's the whole bug right there.
  const auto matchMethod = KOREADER_STORE.getMatchMethod();
  const std::string hash = computeDocumentHash(epubPath);
  LOG_DBG("KOAuto", "Pull: doc='%s' match=%s hash=%s", epubPath.c_str(),
          matchMethod == DocumentMatchMethod::FILENAME ? "filename" : "binary",
          hash.empty() ? "(empty)" : hash.c_str());
  if (hash.empty()) {
    LOG_DBG("KOAuto", "Pull: gated out -- empty document hash");
    return;
  }

  if (!connectToSavedWifi()) {
    LOG_DBG("KOAuto", "Pull: WiFi connect failed or timed out, giving up");
    return;
  }
  LOG_DBG("KOAuto", "Pull: WiFi connected (%s)", WiFi.SSID().c_str());

  KOReaderProgress remote{};
  const auto getResult = KOReaderSyncClient::getProgress(hash, remote, userRequestedAbort);
  disconnectWifi();  // one request either way; done with the radio regardless of outcome
  LOG_INF("KOAuto", "Pull HTTP %d", KOReaderSyncClient::lastHttpCode);
  LOG_DBG("KOAuto", "Pull: remote fetch -> %s (http=%d)", KOReaderSyncClient::errorString(getResult),
          KOReaderSyncClient::lastHttpCode);

  if (getResult != KOReaderSyncClient::OK) {
    // NOT_FOUND here means the server has never seen this hash -- on a cross-device mismatch this
    // is exactly what fires on every pull, silently, forever: check the hash logged above against
    // the other device's.
    LOG_DBG("KOAuto", "Pull: no usable remote progress (%s), leaving local position",
            KOReaderSyncClient::errorString(getResult));
    return;
  }

  // First local book.bin build for this device happens here if it's never been opened locally --
  // see loadEpubForSync()'s comment. Deferred until after the network round trip so the common
  // "no WiFi" / "no remote progress" cases never pay for it.
  auto epub = std::make_shared<Epub>(epubPath, "/.crosspoint");
  if (!loadEpubForSync(*epub, /*buildIfMissing=*/true)) {
    LOG_DBG("KOAuto", "Pull: could not load epub, skipping");
    return;
  }

  int spineIndex = 0;
  int pageNumber = 0;
  int pageCount = 0;
  const bool hadLocal = EpubReaderUtils::loadProgress(epub->getCachePath(), spineIndex, pageNumber, pageCount);
  const float chapterProgress = syncChapterFraction(pageNumber, pageCount);
  const float localPercentage = hadLocal ? epub->calculateProgress(spineIndex, chapterProgress) : 0.0f;

  LOG_INF("KOAuto", "Pull compare local=%.5f remote=%.5f", localPercentage, remote.percentage);
  LOG_DBG("KOAuto", "Pull: remote=%.4f%% (device=%s has_rich_position=%d) local=%.4f%% (hadLocal=%d spine=%d page=%d/%d)",
          remote.percentage * 100, remote.device.c_str(), remote.position.has_value(), localPercentage * 100, hadLocal,
          spineIndex, pageNumber, pageCount);

  if (remote.percentage <= localPercentage) {
    LOG_DBG("KOAuto", "Pull: local (%.4f) already >= remote (%.4f), leaving local position", localPercentage,
            remote.percentage);
    return;
  }
  LOG_DBG("KOAuto", "Pull: remote is further, mapping to a local position");

  // Prefer the exact spine/page from a CrossPoint sync server when available (lossless); fall back
  // to xpath/percentage mapping otherwise -- store-and-forward, not re-derived: both paths apply
  // the server's own fields via ProgressMapper as-is.
  std::optional<CrossPointPosition> mapped;
  if (remote.position.has_value()) {
    mapped = ProgressMapper::fromRichPosition(epub, *remote.position, renderer);
    LOG_DBG("KOAuto", "Pull: rich-position mapping %s", mapped.has_value() ? "succeeded" : "failed, falling back");
  }
  if (!mapped.has_value()) {
    const SavedProgressPosition koPos{remote.progress, remote.percentage};
    mapped = ProgressMapper::toCrossPoint(epub, koPos, renderer, /*currentSpineIndex=*/-1,
                                          /*totalPagesInCurrentSpine=*/0);
    LOG_DBG("KOAuto", "Pull: xpath/percentage mapping %s", mapped.has_value() ? "succeeded" : "failed");
  }
  if (!mapped.has_value()) {
    LOG_ERR("KOAuto", "Pull: found further remote progress but could not map it to a local position, giving up");
    return;
  }
  LOG_DBG("KOAuto", "Pull: mapped to spine=%d page=%d/%d", mapped->spineIndex, mapped->pageNumber, mapped->totalPages);

  if (!EpubReaderUtils::saveProgress(*epub, mapped->spineIndex, mapped->pageNumber, mapped->totalPages)) {
    LOG_ERR("KOAuto", "Pull: found further remote progress but failed to save it locally");
    return;
  }
  rememberReceivedPage(epub->getCachePath(), mapped->spineIndex, mapped->pageNumber);
  if (mapped->textHint[0] || (mapped->totalPages <= 1 && mapped->chapterFraction > 0.0f)) {
    pendingPath = epubPath;
    pendingSpine = mapped->spineIndex;
    pendingText = mapped->textHint;
    pendingFraction = mapped->chapterFraction;
  }
  LOG_DBG("KOAuto", "Pull: applied remote position (local was %.4f, remote %.4f) -> spine=%d page=%d/%d",
          localPercentage, remote.percentage, mapped->spineIndex, mapped->pageNumber, mapped->totalPages);
}

}  // namespace KOReaderAutoSync
