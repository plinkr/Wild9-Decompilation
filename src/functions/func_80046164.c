// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_80046164(void) {
    D_8007B350_Type* state;
    EntityData* data;
    s32 mode;

    func_8003C104(D_8007776C);
    data = D_8007776C->data;
    data->unk190.unkBE[0].unk2 = 0x300;
    data->unk190.unk32 = 999;
    data->unk190.unk45 = 0;
    D_80077944 = 0;
    data->unk190.unk0 |= 0x40;
    data->unk4.half[0] &= ~4;
    state = &D_8007B350.vars;
    D_80077868 = state->unk24 == 0 ? 0x80 : 0x40;
    D_80077804 = -1;
    func_800460F4(&D_8007F630);
    D_8007F630.unk34 = 1;
    D_8007F630.unk8 = -4000;
    D_80077B40[0] = func_8001F820(-D_8007F630.unk24, D_8007F630.unk24);
    D_80077B40[1] = func_8001F820(-D_8007F630.unk24, D_8007F630.unk24);
    D_80077B40[2] = 0;
    D_8007791C = -1;
    // !FAKE: reading unk300 before the next store gives the ternary $v0.
    mode = state->unk300;
    D_80077AC8 = 0;
    D_80077A98 = mode == 0 ? 3 : 5;
    ENTITY_SET_UNKB8(data, 0);
}
