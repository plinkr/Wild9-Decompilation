// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "world.h"
#include "solid.h"
#include "actor.h"

s32 func_8003A6F0(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    EntityData* data = ent->data;
    Entity* other = data->contact;
    EntityData* otherData;
    VECTOR v;
    s32 n;

    if (other == NULL) {
        return 1;
    }
    otherData = other->data;
    if (otherData->pathState.flags.half[0] & 0x200) {
        return 1;
    }
    if (ent != D_80077864) {
        return 1;
    }
    if (other == g_PlayerEntity) {
        return 1;
    }
    if (!(otherData->props.flags & 0x40000000) &&
        !(otherData->props.unk4 & 0x40000000)) {
        if (!(otherData->props.flags & 0x1000)) {
            otherData->props.velocity[0].unk10 +=
                data->props.velocity[0].unk14 >> 1;
            otherData->props.velocity[1].unk10 +=
                data->props.velocity[1].unk14 >> 1;
            otherData->props.velocity[2].unk10 +=
                data->props.velocity[2].unk14 >> 1;
            otherData->props.velocity[0].unkC +=
                data->props.velocity[0].unk14 >> 2;
            otherData->props.velocity[1].unkC +=
                data->props.velocity[1].unk14 >> 2;
            otherData->props.velocity[2].unkC +=
                data->props.velocity[2].unk14 >> 2;
            otherData->props.flags &= ~0x1C0000;
            otherData->props.unk4 &= ~0x1C0000;
        }
        v.vx = data->props.velocity[0].unk14;
        v.vy = data->props.velocity[1].unk14;
        v.vz = data->props.velocity[2].unk14;
        if (ApproxDist3d(&v) > 0x190000) {
            otherData->props.flags |= 0x10;
            if (func_8002A0A8(otherData, -0x14D - data->props.unk3C) == 0) {
                for (n = otherData->unkC; n != 0; n--) {
                    ActorCreateAtParent(other, 0x25, 7);
                }
            }
        }
    }
    data->props.flags |= 0x40000000;
    otherData->props.flags |= 0x40000000;
    return 1;
}
