// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_8001ECCC(void) {
    s32 temp_a0;
    s32 var_a1;
    void* var_v1;

    var_v1 = *D_8007D1B0;
    var_a1 = 0;
    while (var_v1 != NULL) {
        temp_a0 = M2C_FIELD(var_v1, s32*, 0x10);
        if (temp_a0 < var_a1) {
            var_a1 = temp_a0;
        }
        var_v1 = M2C_FIELD(var_v1, void**, 8);
    }
    return -var_a1;
}
