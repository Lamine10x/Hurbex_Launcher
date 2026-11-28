#include "hurbex/ui/CalendarLabels.h"

namespace hurbex {

std::vector<bool> monthLabelColumns(const std::vector<int>& weekMonths, int minGap) {
    std::vector<bool> shown(weekMonths.size(), false);
    int lastShown = -1;
    for (int column = 0; column < static_cast<int>(weekMonths.size()); ++column) {
        const bool starts = column == 0 || weekMonths[column] != weekMonths[column - 1];
        if (!starts) {
            continue;
        }
        if (lastShown >= 0 && column - lastShown < minGap) {
            shown[lastShown] = false; // too close: the previous (partial) month gives way
        }
        shown[column] = true;
        lastShown = column;
    }
    return shown;
}

} // namespace hurbex
