// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_80018D98(u32 arg0) {
    if ((arg0 <= 0x1F7FFFFFU) || ((u32)(arg0 + 0xE07FFC00) <= 0x607FFBFFU) ||
        (arg0 > 0x80200000U)) {
        D_80077558 += 1;
        return;
    }
    M2C_FIELD(arg0, s16*, 0x1BA) = 0;
    func_80018E14((s32)arg0);
}
