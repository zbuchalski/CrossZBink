#pragma once

// A KOSync location uses the first and last pages as the two endpoints.
// Use the same coordinates for comparison, upload and the inverse mapping.
constexpr float syncChapterFraction(int page, int count) {
  if (page <= 0 || count <= 1) return 0.0f;
  if (page >= count - 1) return 1.0f;
  return static_cast<float>(page) / static_cast<float>(count - 1);
}
