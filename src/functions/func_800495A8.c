// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_800495A8(ScriptCtx* ctx) {
    EntityData* data;
    s32 index;
    s32 z;

    data = ctx->unk44->data;
    index = data->unk160[0];
    z = D_8007BF48[0] + D_80077820[index] + data->unk160[2];
    while (z < -0x31F) {
        z += D_80077820[15];
    }
    if (z < D_8007C828.unk8 + 0x2A0 && z > D_8007C828.unk8 - 0x540 &&
        D_80077834[index]->unkC == 13) {
        D_8007C828.unk10 -=
            D_8006FE08[(data->unk190.unkBE[2].unk2 + 0xF00) & 0xFFF] >> 23;
        D_8007C828.unk14 -=
            D_8006FE08[(data->unk190.unkBE[2].unk2 + 0xB00) & 0xFFF] >> 23;
    }
    if (z < D_8007F630.unk8 + 0x2A00 && z > D_8007F630.unk8 - 0x540 &&
        D_80077834[index]->unkC == 13 && z < D_8007F630.unk8 + 0xA80) {
        D_8007F630.unk10 -=
            D_8006FE08[(data->unk190.unkBE[2].unk2 + 0xF00) & 0xFFF] >> 24;
        D_8007F630.unk14 -=
            D_8006FE08[(data->unk190.unkBE[2].unk2 + 0xB00) & 0xFFF] >> 24;
    }
    if (D_80077B58 == index && z > D_80077820[14] - 0x320) {
        data->unk4.half[0] |= 0x10;
    } else {
        data->unk190.unkBE[2].unk2 += D_80077834[index]->unk14;
        data->unk2CC.unk20 = (D_80077C08[0] + D_8007BF40[0] + D_80077A6C) << 12;
        data->unk2CC.unk24 = (D_80077C08[1] + D_8007BF40[1] + D_80077A70) << 12;
        data->unk2CC.unk28 = (D_80077C08[2] + z) << 12;
    }
    if (data->unk160[1] == 0 && data->unk2CC.unk28 < -0x1000000) {
        data->unk160[1] = 1;
        if (D_8007C828.unk68 != 1 || (D_80077834[index]->unkE != 0xC6 &&
                                      D_80077834[index]->unkE != 0xC7)) {
            func_8004F5F4(D_80077834[index]->unkE, 0x3FFF, 0x40, 1);
        }
    }
}
