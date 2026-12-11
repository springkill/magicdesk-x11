#include "../lorie/src/main/cpp/lorie/monitor_layout.h"
#include "../lorie/src/main/cpp/lorie/window_placement.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    LorieShellRect none = {0}, wide = {0, 0, 3840, 2160}, side = {3840, 600, 3840 + 2400, 600 + 1696};
    assert(lorieMonitorEmpty(none) && !lorieMonitorEmpty(wide));
    assert(lorieMonitorValid(wide) && lorieMonitorValid(side));
    assert(!lorieMonitorValid(none));
    assert(!lorieMonitorValid((LorieShellRect){-1, 0, 10, 10}));
    assert(!lorieMonitorValid((LorieShellRect){0, 0, 0, 10}));
    assert(!lorieMonitorValid((LorieShellRect){0, 0, LORIE_MONITOR_EXTENT + 1, 10}));

    // Two displays side by side, the second lower: the root covers both, leaving a dead corner.
    LorieShellRect layout[] = {wide, side};
    int width = 7, height = 7;
    assert(lorieMonitorBounds(layout, 2, &width, &height));
    assert(width == 6240 && height == 2296);
    // Invalid entries are ignored; none left keeps the previous size.
    LorieShellRect broken[] = {{-5, 0, 10, 10}, none};
    assert(!lorieMonitorBounds(broken, 2, &width, &height) && width == 6240 && height == 2296);
    LorieShellRect stacked[] = {{0, 2160, 1920, 3240}, {0, 0, 3840, 2160}};
    assert(lorieMonitorBounds(stacked, 2, &width, &height) && width == 3840 && height == 3240);

    // Normalized host input lands inside its own monitor, not the whole root.
    assert(lorieOutputAxis(0, side.left, side.right - side.left) == 3840);
    assert(lorieOutputAxis(10000, side.left, side.right - side.left) == 6239);
    assert(lorieOutputAxis(5000, side.top, side.bottom - side.top) == 600 + 847);

    // A guest display manager restoring its own layout cannot move or resize a monitor.
    assert(lorieMonitorKeeps(side, 3840, 600, 2400, 1696));
    assert(!lorieMonitorKeeps(side, 0, 0, 2400, 1696));
    assert(!lorieMonitorKeeps(side, 3840, 600, 3840, 2160));

    assert(lorieMonitorMillimetres(3840, 192) == 508);
    assert(lorieMonitorMillimetres(1, 1536) == 1);
    assert(lorieMonitorMillimetres(100, 0) == 1);
    puts("monitor layout: ok");
    return 0;
}
