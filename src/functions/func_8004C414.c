// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void* func_8004C414(s32 arg0) {
    void* var_v1;

    var_v1 = M2C_FIELD(D_8007768C, void**, 0x10);
    while (var_v1 != NULL && (M2C_FIELD(var_v1, s32*, 8) != 0 ||
                              M2C_FIELD(var_v1, u16*, 0xC) != arg0)) {
        var_v1 = M2C_FIELD(var_v1, void**, 0);
    }
    return var_v1;
}
