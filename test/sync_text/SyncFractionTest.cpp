#include <gtest/gtest.h>

#include "KOReaderSync/SyncFraction.h"

TEST(SyncFraction, LastPageMatchesUploadEvenWhenOldComparisonWouldSkip) {
  constexpr float remote = 0.94f;
  EXPECT_LT(9.0f / 10, remote);
  EXPECT_GT(syncChapterFraction(9, 10), remote);
  EXPECT_FLOAT_EQ(syncChapterFraction(9, 10), 1.0f);
}

TEST(SyncFraction, NoDivisionForMissingLayoutOrSinglePage) {
  EXPECT_FLOAT_EQ(syncChapterFraction(7, 0), 0.0f);
  EXPECT_FLOAT_EQ(syncChapterFraction(0, 1), 0.0f);
  EXPECT_FLOAT_EQ(syncChapterFraction(-1, 4), 0.0f);
  EXPECT_FLOAT_EQ(syncChapterFraction(5, 4), 1.0f);
}

TEST(SyncFraction, RoundTripsEveryPageWithTheMapperRoundingRule) {
  for (int count = 2; count <= 200; ++count) {
    for (int page = 0; page < count; ++page) {
      const auto fraction = syncChapterFraction(page, count);
      EXPECT_EQ(static_cast<int>(fraction * (count - 1) + 0.5f), page);
    }
  }
}
