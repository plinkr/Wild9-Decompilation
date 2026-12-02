// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_8003AE34(ScriptCtx* ctx) {
    u8 which;
    s32 dst;
    Entity* ent;
    Entity* target;
    EntityData* data;
    EntityData* other;
    VECTOR d;

    ent = ctx->unk44;
    D_8007782C_READ8(which);
    data = ent->data;
    dst = func_8003BE8C_inline();
    target = func_8001BC64(ent, which);
    if (target == NULL) {
        D_80077558++;
        return 1;
    }
    other = target->data;
    d.vx = (other->unk2CC.unk20 - data->unk2CC.unk20) >> 12;
    d.vy = (other->unk2CC.unk24 - data->unk2CC.unk24) >> 12;
    d.vz = (other->unk2CC.unk28 - data->unk2CC.unk28) >> 12;
    ctx->unk8[dst] = func_80027CA8(&d);
    return 1;
}
