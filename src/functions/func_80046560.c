// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "tiles.h"
#include "actor.h"

void func_80046560(ScriptCtx* ctx) {
    EntityData* data;

    D_800779F0 = ctx->unk44;
    if (D_8007B350.vars.unk300 == 0) {
        D_80077A44 = &D_8007AFB8;
    } else if (D_8007B350.vars.unk300 == 1) {
        D_80077A44 = &D_8007B0A8;
    }
    SetFogNearFar(10000, 15000, 0x105);
    SetFarColor(0, 0, 0);
    BgColorSet(0, 0, 0);
    func_80046004();
    D_8007776C = ActorCreate(0xA4, 0);
    func_8004637C();
    D_80077C00 = ActorCreate(0xB6, 2);
    data = D_80077C00->data;
    data->props.flags &= ~0xC0;
    data->flags.half[0] |= 0x100;
}
