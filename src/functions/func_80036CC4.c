// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"

void func_80036CC4(u8* data, u8 field, s32 value) {
    u8* var;

    if (field > 0x80) {
        return;
    }
    var = data + D_8006EEB0[field].offset;
    switch (D_8006EEB0[field].size) {
    case 1:
        *var += value;
        break;
    case 2:
        *(s16*)var += value;
        break;
    case 4:
        *(s32*)var += value;
        break;
    }
}
