// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_80053E6C(s32 which, s32* outX, s32* outY) {
    s32 x;
    s32 y;

    switch (which) {
    case 0:
        x = 0x25;
        y = 9;
        break;
    case 1:
        x = 0x37;
        y = 0x1A;
        break;
    case 2:
        x = 0x23;
        y = 0xCD;
        break;
    case 3:
        // The clamped counter lives in x: a local of its own swaps x and y.
        x = D_8007B2F0.unk0;
        if (x > 999) {
            x = 999;
        }
        if (x < 0) {
            x = 0;
        }
        if (x >= 0x22C) {
            x = D_80073FBC[2].unk0;
            y = D_80073FBC[2].unk2;
        } else if (x >= 0xDF) {
            x = D_80073FBC[1].unk0;
            y = D_80073FBC[1].unk2;
        } else {
            x = D_80073FBC[0].unk0;
            y = D_80073FBC[0].unk2;
        }
        break;
    case 5:
        x = 0x14;
        y = 0x14;
        break;
    case 6:
        x = 0x12C;
        y = 0x14;
        break;
    default:
        x = 0x40;
        y = 0x22;
        break;
    }
    *outX = x - D_80081258.unk4;
    *outY = y - D_80081258.unk6;
}
