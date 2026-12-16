// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "camera.h"

void func_8002C4C0(ScriptCtx* ctx) {
    s32 base[3];
    EntityData* data = ctx->unk44->data;
    func_8004C8F0_Obj* trail = data->unk3E4;
    Entity* target = data->contact;
    EntityData* other = target->data;
    EntityData* holder;
    func_8004C8F0_Point* point;

    if (data->held != NULL) {
        return;
    }
    if (other->props.unk3A & 8) {
        point = &trail->unk1C[data->contactBox->unk5];
        point->unk0 |= 1;
        point->unk1C[0] = 0;
        point->unk1C[1] = 0;
        point->unk1C[2] = 0;
        return;
    }
    if (ctx->unk8[4] < 2 && !(other->props.unk3A & 4) &&
        other->props.flags >= 0 && !(other->unk4.half[0] & 0x11)) {
        data->held = target;
        other->props.flags |= 4;
        other->unk4.half[0] |= 0x40;
        data->unk160[0] = 0;
        holder = data->parent->data;
        D_80077864 = target;
        base[0] = func_8002AA9C(&holder->pathState, &other->pathState.x);
        base[1] = other->pathState.y - trail->unk4[1];
        D_8007B350.vars.unkEC = ApproxDist2d(base[0], base[1]);
        holder->unk160[8] = 0;
        data->props.rot[0].accel = 0x11;
        data->props.rot[0].maxSpeed = 0x93;
        data->props.rot[0].target = 0;
        data->props.rot[0].speed = 0;
        data->props.rot[0].damping = 0xF5C;
        data->props.rot[0].flags = (data->props.rot[0].flags | 0xC) & ~1;
        D_80077AF8 = 0xBB8000;
        data->props.rot[0].angle = -Atan2(base[0], base[1]) + 0x800;
    }
}
