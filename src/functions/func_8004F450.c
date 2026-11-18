// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_8004F450(s32 arg0) {
    s32* var_v0;
    s32 temp_a0;
    s32 var_v1;

    var_v1 = 0;
    if (arg0 & 0x8000) {
        temp_a0 = arg0 & 0xFFF;
        if ((D_800776B0 != NULL) && (temp_a0 < *D_800776B0)) {
            var_v1 = *(s32*)((temp_a0 * 4) + D_800776B8);
        }
    } else if ((D_800776AC == NULL) || (arg0 < *D_800776AC)) {
        var_v1 = *(s32*)((arg0 * 4) + D_800776B4);
    }
    return var_v1;
}
