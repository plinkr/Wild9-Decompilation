// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/press/libpress.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_80067AC8(s32 mode) {
    switch (mode) {
    case 0:
        *D_80076618 = 0x80000000;
        *D_800765EC = 0;
        *D_800765F8 = 0;
        *D_80076618 = 0x60000000;
        func_80067BB8((u32*)D_800764D4, 0x20);
        func_80067BB8((u32*)D_80076558, 0x20);
        return;
    case 1:
        *D_80076618 = 0x80000000;
        *D_800765EC = 0;
        *D_800765F8 = 0;
        *D_800765F8;
        *D_80076618 = 0x60000000;
        return;
    default:
        printf(D_80069D38, mode);
        return;
    }
}
