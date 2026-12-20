// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "rng.h"

void func_80046164(void) {
    D_8007B350_Type* state;
    EntityData* data;

    func_8003C104(D_8007776C);
    data = D_8007776C->data;
    data->props.rot[0].angle = 0x300;
    data->props.hitPoints = 999;
    data->props.unk45 = 0;
    D_80077944 = 0;
    data->props.flags |= 0x40;
    data->flags.half[0] &= ~4;
    state = &D_8007B350.vars;
    D_80077868 = state->difficulty == 0 ? 0x80 : 0x40;
    D_80077804 = -1;
    func_800460F4(&D_8007F630);
    D_8007F630.unk34 = 1;
    D_8007F630.unk8 = -4000;
    D_80077B40[0] = RngRange(-D_8007F630.unk24, D_8007F630.unk24);
    D_80077B40[1] = RngRange(-D_8007F630.unk24, D_8007F630.unk24);
    D_80077B40[2] = 0;
    D_8007791C = -1;
    D_80077AC8 = 0;
    if (state->unk300 == 0) {
        D_80077A98 = 3;
    } else {
        D_80077A98 = 5;
    }
    ENTITY_SET_UNKB8(data, 0);
}
