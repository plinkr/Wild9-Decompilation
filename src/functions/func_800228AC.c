// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Angle of the vector (x, y): the octant base from D_8006C410 plus or minus
// the D_8006C420 entry of min / max in 12 bit fixed point.
s32 func_800228AC(s32 x, s32 y) {
    s16 octant;
    s16 sign;
    s32 max;
    s32 ratio;

    octant = 0;
    sign = 1;
    if (y < 0) {
        sign = -1;
        y = -y;
        octant = 1;
    }
    if (x < 0) {
        sign = -sign;
        x = -x;
        octant += 2;
    }
    if (x < y) {
        max = y;
    } else {
        sign = -sign;
        octant += 4;
        max = x;
        x = y;
    }
    if (x < 0x80000) {
        ratio = (x << 12) / max;
    } else {
        ratio = x / (max >> 12);
    }
    if (sign < 0) {
        return D_8006C410[octant] - D_8006C420[ratio];
    }
    return D_8006C410[octant] + D_8006C420[ratio];
}
