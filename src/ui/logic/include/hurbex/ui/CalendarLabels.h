#pragma once
// Month names above the year calendar of the statistics (one column per week).
//
// A name goes on the column where its month starts. When two months start too close together
// (the calendar begins with the last days of a month, then the next month one column later),
// their names would overlap ("NOVDÉC"): only the later one stays, the one of the whole month.
//
// Pure code (no RmlUi): unit-tested in tests/test_calendar_labels.cpp.

#include <vector>

namespace hurbex {

// Columns that need at least this many columns before the next month name (a name such as
// "SEPT" is about three columns wide).
inline constexpr int kMonthLabelMinGap = 3;

// `weekMonths`: the month (1-12) of the first day of each column, left to right. Returns, for
// each column, whether its month name is shown.
[[nodiscard]] std::vector<bool> monthLabelColumns(const std::vector<int>& weekMonths, int minGap = kMonthLabelMinGap);

} // namespace hurbex
