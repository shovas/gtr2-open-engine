/* SPDX-License-Identifier: MPL-2.0 */
/* Shared time decomposition for menu standings and career statistics. */
#pragma once

#include <limits.h>
#include <math.h>
#include <stdint.h>

/* Non-negative finite seconds rounded to milliseconds before splitting.
   Keep minutes representable as int for the existing menu formats. */
static int apps_time_parts(float t, int *minutes, int *seconds, int *millis) {
    double rounded;
    uint64_t total;
    if (!isfinite(t) || t < 0.0f) return 0;
    rounded = nearbyint((double)t * 1000.0);
    if (rounded > (double)INT_MAX * 60000.0 + 59999.0) return 0;
    total = (uint64_t)rounded;
    *minutes = (int)(total / 60000u);
    *seconds = (int)((total / 1000u) % 60u);
    *millis = (int)(total % 1000u);
    return 1;
}
