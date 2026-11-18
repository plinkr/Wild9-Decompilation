// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

void* func_8004AF38(void* arg0) {
    void* temp_v0;
    void* temp_v0_2;

    temp_v0 = func_8001E7BC(0x64);
    if (temp_v0 != NULL) {
        func_8004AEE0(temp_v0);
        temp_v0_2 = M2C_FIELD(arg0, void**, 0x15C);
        if (temp_v0_2 != NULL) {
            M2C_FIELD(temp_v0_2, void**, 4) = temp_v0;
        }
        M2C_FIELD(temp_v0, s32*, 4) = 0;
        M2C_FIELD(temp_v0, void**, 0) = (void*)M2C_FIELD(arg0, void**, 0x15C);
        M2C_FIELD(arg0, void**, 0x15C) = temp_v0;
    }
    return temp_v0;
}
