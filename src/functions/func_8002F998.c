// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

void func_8002F998(void* arg0) {
    func_80025F44(
        (u8*)(M2C_FIELD(arg0, s32*, 0x4C) + M2C_FIELD(arg0, s32*, 0x24)),
        M2C_FIELD(arg0, s32*, 0x18), M2C_FIELD(arg0, s32*, 0x1C),
        M2C_FIELD(arg0, s32*, 0x20));
}
