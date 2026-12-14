#include <gtest/gtest.h>

#include <vector>

#include "src/activities/reader/SyncTextMatch.h"

namespace {
const std::string hint = "Wherewilltheparagraphbegin";

int locate(const std::vector<std::string>& pages, int fallback = 0) {
  return syncTextPage(hint, 1, static_cast<int>(pages.size()), fallback,
                      [&](int page) { return pages.at(page); });
}

TEST(SyncText, FirstPageOfSplitWordOwnsTheMatch) {
  EXPECT_EQ(locate({"previous", "Where will the para-", "graph begin?"}), 1);
}

TEST(SyncText, AmbiguousTextKeepsEstimate) {
  EXPECT_EQ(locate({"prefix", hint, hint}), 0);
  EXPECT_EQ(locate({"prefix", hint + " " + hint}), 0);
}

TEST(SyncText, NoMatchKeepsEstimate) {
  EXPECT_EQ(locate({"previous", "unrelated text", ""}, 2), 2);
}

TEST(SyncText, ShortHintSkipsPageReads) {
  const auto unexpected = [](int) {
    ADD_FAILURE() << "short hints should not page through the EPUB";
    return std::string{};
  };
  EXPECT_EQ(syncTextPage("too short", 1, 4, 3, unexpected), 3);
}
}  // namespace
