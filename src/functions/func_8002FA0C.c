// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

void func_8002FA0C(void* arg0) {
    M2C_FIELD(arg0, s32*, 0x18) =
        func_800258EC(M2C_FIELD(arg0, s32*, 0x4C) + M2C_FIELD(arg0, s32*, 0x18),
                      M2C_FIELD(arg0, s32*, 0x1C));
}
