// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"

void func_800171E8(EntityData* data) {
    register s32 delta asm("v0");
    register s32 angle asm("a1");

    angle = data->unk2CC.unk36;

    if (angle >= 0x801) {
        delta = angle - 0x1000;
    } else {
        delta = angle;
    }

    func_8001719C(data, delta << 8, 0x100000);
}
