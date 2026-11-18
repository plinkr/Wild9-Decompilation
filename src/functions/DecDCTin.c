// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/press/libpress.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"

void DecDCTin(u32* buf, s32 mode) {
    if (mode & 1) {
        *buf &= ~0x08000000;
    } else {
        *buf |= 0x08000000;
    }
    if (mode & 2) {
        *buf |= 0x02000000;
    } else {
        *buf &= ~0x02000000;
    }
    func_80067BB8(buf, *(u16*)buf);
}
