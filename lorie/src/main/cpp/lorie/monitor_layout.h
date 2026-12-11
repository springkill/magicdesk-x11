#pragma once
#include <stdbool.h>
#include "shell_surface.h"

// Monitors of one extended root: each whole-screen output presents one rectangle of the
// root window. Pure geometry, shared by the server and its host tests.
#define LORIE_MONITOR_LIMIT 4
#define LORIE_MONITOR_EXTENT 16384

static inline bool lorieMonitorEmpty(LorieShellRect rect) {
    return rect.left == 0 && rect.top == 0 && rect.right == 0 && rect.bottom == 0;
}

// A monitor lies in root coordinates: non-negative, non-empty and within the RandR size limit.
static inline bool lorieMonitorValid(LorieShellRect rect) {
    return rect.left >= 0 && rect.top >= 0 && rect.left < rect.right && rect.top < rect.bottom
            && rect.right <= LORIE_MONITOR_EXTENT && rect.bottom <= LORIE_MONITOR_EXTENT;
}

// The root is the bounding box of its monitors, anchored at the root origin. Returns false
// when no monitor is valid, leaving width and height unchanged.
static inline bool lorieMonitorBounds(const LorieShellRect* monitors, unsigned count, int* width, int* height) {
    int right = 0, bottom = 0;
    bool found = false;
    for (unsigned i = 0; i < count; i++) {
        if (!lorieMonitorValid(monitors[i])) continue;
        found = true;
        if (monitors[i].right > right) right = monitors[i].right;
        if (monitors[i].bottom > bottom) bottom = monitors[i].bottom;
    }
    if (found) { *width = right; *height = bottom; }
    return found;
}

// The host owns an extended root's layout: a client's CRTC request is accepted only when it
// keeps the monitor's assigned position and size.
static inline bool lorieMonitorKeeps(LorieShellRect monitor, int x, int y, int width, int height) {
    return x == monitor.left && y == monitor.top
            && width == monitor.right - monitor.left && height == monitor.bottom - monitor.top;
}

// Monitor sizes in millimetres at the server's single DPI.
static inline int lorieMonitorMillimetres(int pixels, int dpi) {
    int value = dpi > 0 ? (int)(pixels * 25.4 / dpi + .5) : 0;
    return value > 0 ? value : 1;
}
