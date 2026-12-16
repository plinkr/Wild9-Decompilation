// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "world.h"
#include "solid.h"

s32 func_8003AE34(ScriptCtx* ctx) {
    u8 which;
    s32 dst;
    Entity* ent;
    Entity* target;
    EntityData* data;
    EntityData* other;
    VECTOR d;

    ent = ctx->unk44;
    SCRIPT_READ8(which);
    data = ent->data;
    dst = func_8003BE8C_inline();
    target = ScriptSelectEntity(ent, which);
    if (target == NULL) {
        g_ErrorCount++;
        return 1;
    }
    other = target->data;
    d.vx = (other->pathState.x - data->pathState.x) >> 12;
    d.vy = (other->pathState.y - data->pathState.y) >> 12;
    d.vz = (other->pathState.z - data->pathState.z) >> 12;
    ctx->unk8[dst] = ApproxDist3d(&d);
    return 1;
}
