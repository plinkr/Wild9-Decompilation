// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

// Releases the sound bank selected by `bank` (0 or 0x8000).
void func_8004F394(s32 bank) {
    if (bank == 0) {
        if (D_800776AC != NULL) {
            D_800776AC = NULL;
        }
        if (D_800776B4 != NULL) {
            func_8001EA44(D_800776B4);
            D_800776B4 = NULL;
        }
        if (D_800776BC != NULL) {
            func_8001EA44(D_800776BC);
            D_800776BC = NULL;
        }
    } else {
        if (D_800776B0 != NULL) {
            D_800776B0 = NULL;
        }
        if (D_800776B8 != NULL) {
            func_8001EA44(D_800776B8);
            D_800776B8 = NULL;
        }
        if (D_800776C0 != NULL) {
            func_8001EA44(D_800776C0);
            D_800776C0 = NULL;
        }
    }
}
