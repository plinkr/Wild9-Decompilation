// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"

void func_80017224(EntityData* data) {
    s32 angle;
    register s32 result asm("a0");

    if ((data->unk190.unk0 & 0x40000) && (data->unk190.unk44 != 0x1B)) {
        angle = data->unk2CC.unk36;
        if (angle > 0x800) {
            angle -= 0x1000;
        }

        result = func_80024300(angle, 0xB000, 8);
        data->unk190.unk4C[0].unkC += result;
        data->unk190.unk4C[1].unk10 += result;
    }
}
