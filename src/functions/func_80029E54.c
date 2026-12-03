// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"

// Returns 1 when the two boxes overlap on all three axes.
s32 func_80029E54(func_80029E54_Aabb* a, func_80029E54_Aabb* b) {
    if (a->max[0] < b->min[0] || a->min[0] > b->max[0] ||
        a->max[2] < b->min[2] || a->min[2] > b->max[2]) {
        return 0;
    }
    if (a->max[1] < b->min[1]) {
        return 0;
    }
    return a->min[1] <= b->max[1];
}
