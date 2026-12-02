// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

s32 func_8004F5B8(s32 arg0) {
    if (arg0 & 0x8000) {
        if (D_800776B0 != NULL) {
            return D_800776B0->unk0;
        }
    } else {
        if (D_800776AC != NULL) {
            return D_800776AC->unk0;
        }
    }
    return -1;
}
