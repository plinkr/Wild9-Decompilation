// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_80018D98(EntityData* data) {
    u32 addr = (u32)data;

    if ((addr <= 0x1F7FFFFFU) || ((u32)(addr + 0xE07FFC00) <= 0x607FFBFFU) ||
        (addr > 0x80200000U)) {
        D_80077558 += 1;
        return;
    }
    data->unk190.unk2A = 0;
    func_80018E14(data);
}
