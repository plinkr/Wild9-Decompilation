// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"

s32 func_80036C18(u8* data, u8 field) {
    u8* var;

    if (field > 0x80) {
        return 0;
    }
    var = data + D_8006EEB0[field].offset;
    switch (D_8006EEB0[field].size) {
    case 1:
        return *(s8*)var;
    case 2:
        return *(s16*)var;
    case 4:
        return *(s32*)var;
    }
    g_ErrorCount++;
    return 0;
}
