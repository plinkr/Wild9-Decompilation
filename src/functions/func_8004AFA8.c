// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8004AFA8(void* arg0, void* arg1) {
    void** temp_v1;
    void* temp_v1_2;

    temp_v1 = M2C_FIELD(arg1, void***, 4);
    if (temp_v1 != NULL) {
        *temp_v1 = M2C_FIELD(arg1, void**, 0);
    }
    temp_v1_2 = M2C_FIELD(arg1, void**, 0);
    if (temp_v1_2 != NULL) {
        M2C_FIELD(temp_v1_2, void***, 4) = (void**)M2C_FIELD(arg1, void***, 4);
    }
    if (M2C_FIELD(arg0, void**, 0x15C) == arg1) {
        M2C_FIELD(arg0, void**, 0x15C) = (void*)M2C_FIELD(arg1, void**, 0);
    }
    func_8001EA44(arg1);
}
