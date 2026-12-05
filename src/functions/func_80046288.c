// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_80046288(s32 idx) {
    func_80045DF0_Rec* rec = D_80077834[idx];
    s32 type;
    Entity* ent;
    EntityData* data;

    type = rec->unkC;
    if (type < 0 || type > 16) {
        type = 0;
    }
    ent = func_80028B98(D_8006FC74[type], 0);
    if (ent != NULL) {
        data = ent->data;
        data->unk160[0] = idx;
        data->unk160[1] = 0;
        data->unk160[2] = 0;
        data->unk190.unk0 &= ~0x80;
        data->unk190.unkBE[2].unk2 = rec->unk12;
        if (D_800778CC == 1) {
            data->unk190.unkBE[2].unk2 +=
                ((D_80077820[14] - D_80077820[idx]) / 48) * rec->unk14;
        }
    }
}
