// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8001DED4(D_8007C788_Pad* pad) {
    s32 buttons = pad->unk0;

    if (buttons & 4) {
        pad->unkC = -0x80;
    } else if (buttons & 8) {
        pad->unkC = 0x80;
    } else {
        pad->unkC = 0;
    }
    buttons = pad->unk0;

    if (buttons & 1) {
        pad->unkE = -0x80;
    } else if (buttons & 2) {
        pad->unkE = 0x80;
    } else {
        pad->unkE = 0;
    }
    pad->unk8 = 0;
    pad->unkA = 0;
}
