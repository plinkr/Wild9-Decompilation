// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"

void func_80036D64(u8* data, u8 field, u8 op, s32 value) {
    u8* var;
    u8 size;
    s32 current;

    if (field > 0x80) {
        return;
    }
    var = data + D_8006EEB0[field].offset;
    size = D_8006EEB0[field].size;
    switch (size) {
    case 1:
        current = *(s8*)var;
        break;
    case 2:
        current = *(s16*)var;
        break;
    case 4:
        current = *(s32*)var;
        break;
    default:
        g_ErrorCount++;
        return;
    }
    switch (op) {
    case 0:
        current |= value;
        break;
    case 1:
        current &= value;
        break;
    }
    switch (size) {
    case 1:
        *var = current;
        break;
    case 2:
        *(s16*)var = current;
        break;
    case 4:
        *(s32*)var = current;
        break;
    }
}
