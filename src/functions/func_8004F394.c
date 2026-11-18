// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_8004F394(s32 arg0) {
    if (arg0 == 0) {
        if (D_800776AC != NULL) {
            D_800776AC = NULL;
        }
        if (D_800776B4 != 0) {
            func_8001EA44((void*)D_800776B4);
            D_800776B4 = 0;
        }
        if (D_800776BC != NULL) {
            func_8001EA44(D_800776BC);
            D_800776BC = NULL;
        }
    } else {
        if (D_800776B0 != NULL) {
            D_800776B0 = NULL;
        }
        if (D_800776B8 != 0) {
            func_8001EA44((void*)D_800776B8);
            D_800776B8 = 0;
        }
        if (D_800776C0 != NULL) {
            func_8001EA44(D_800776C0);
            D_800776C0 = NULL;
        }
    }
}
