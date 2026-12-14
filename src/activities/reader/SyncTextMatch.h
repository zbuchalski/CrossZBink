#pragma once

#include <algorithm>
#include <string>

// Match the first letters following the KOReader XPointer against actual
// typeset pages, tolerating line breaks, punctuation and split words. Only
// keep one page plus a short suffix. A match can span a page break.
template <typename ReadPage>
int syncTextPage(const std::string& hint, int estimate, int count, int fallback, ReadPage readPage) {
  if (hint.size() < 20 || count <= 0) return fallback;
  std::string suffix;
  int found = -1;
  for (int i = std::max(0, estimate - 4); i < std::min(count, estimate + 6); ++i) {
    std::string text = readPage(i);
    text.erase(std::remove_if(text.begin(), text.end(), [](unsigned char c) {
                 return !((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'));
               }), text.end());
    text.insert(0, suffix);
    const auto pos = text.find(hint);
    if (pos != std::string::npos) {
      if (found >= 0 || text.find(hint, pos + 1) != std::string::npos) return fallback;
      found = pos < suffix.size() ? i - 1 : i;
    }
    const auto keep = std::min(text.size() - suffix.size(), hint.size() - 1);
    suffix.assign(text, text.size() - keep, keep);
  }
  return found >= 0 ? found : fallback;
}
