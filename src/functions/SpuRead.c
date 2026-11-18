// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/spu/s_r.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

u32 SpuRead(u8* addr, u32 size) {
    if (size > 0x7EFF0) {
        size = 0x7EFF0;
    }
    _spu_Fw(addr, size);
    if (D_80075EA0 == 0) {
        D_80075E9C = 0;
    }
    return size;
}
