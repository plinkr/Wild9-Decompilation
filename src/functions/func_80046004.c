// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_80046004(void) {
    s32 i;
    Entity* ent;
    EntityData* data;

    D_80077820 = func_8001E920(16 * sizeof(s32));
    D_80077834 = func_8001E920(15 * sizeof(func_80045DF0_Rec*));
    D_80077AF0 = func_8001E920(15 * sizeof(s16));
    D_80077750 = func_8001E920(15 * sizeof(Entity*));
    D_80077A04 = func_8001E920(0x78);
    D_80077970 = NULL;
    D_80077884 = 0;
    for (i = 0; i < 15; i++) {
        ent = func_80028B98(0x48, 0);
        data = ent->data;
        data->unk160[0] = i;
        data->unk4.half[0] |= 0x100;
        data->props.flags &= ~0xC0;
        data->unk2CC.unk20 = D_80077C08[0] << 12;
        data->unk2CC.unk24 = (D_80077C08[1] - 400) << 12;
        D_80077750[i] = NULL;
        D_80077AF0[i] = -1;
        func_8003C104(ent);
    }
}
