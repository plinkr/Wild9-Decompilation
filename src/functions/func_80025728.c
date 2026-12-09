// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "heap.h"

// Allocates two POLY_GT4 buffers of `count` primitives and two byte buffers
// of `count + 50` (func_80025DF4 selects one of each per frame).
void func_80025728(s32 count) {
    POLY_GT4* prims =
        HeapAlloc(count * 2 * sizeof(POLY_GT4) + (count + 50) * 2);
    u8* bytes;

    D_80077B08[0] = prims;
    prims += count;
    D_80077B08[1] = prims;
    bytes = (u8*)(prims + count);
    D_80077AB0[0] = bytes;
    D_80077B48 = count;
    D_80077AB0[1] = bytes + count + 50;
    D_800777CC = 0;
    D_80077A68 = 0;
    D_80077B54 = 0;
}
