// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "path.h"

void func_8002C1A8(ScriptCtx* ctx, Entity* a, Entity* b) {
    s32 base[3];
    EntityData* data = a->data;
    EntityData* other = b->data;
    EntityData* holder = data->parent->data;
    s32 value;
    s32 delta;

    if ((D_8007C788[0].unk0 & 1) && (D_80077AF8 -= 0x64000) < 0x7D0000) {
        D_80077AF8 = 0x7D0000;
    } else if ((D_8007C788[0].unk0 & 2) && (D_80077AF8 += 0x64000) > 0xFA0000) {
        D_80077AF8 = 0xFA0000;
    }
    if (D_8007B350.vars.unkEC > D_80077AF8 &&
        (D_8007B350.vars.unkEC -= 0x96000) < D_80077AF8) {
        D_8007B350.vars.unkEC = D_80077AF8;
    } else if (D_8007B350.vars.unkEC < D_80077AF8 &&
               (D_8007B350.vars.unkEC += 0x96000) > D_80077AF8) {
        D_8007B350.vars.unkEC = D_80077AF8;
    }
    base[0] =
        -func_80024300(D_8007B350.vars.unkEC,
                       D_8006FE08[data->props.rot[0].angle & 0xFFF] >> 16, 12);
    base[1] =
        func_80024300(D_8007B350.vars.unkEC,
                      (s16)D_8006FE08[data->props.rot[0].angle & 0xFFF], 12);
    base[0] -= func_8002AA9C(&other->pathState, &data->pathState.x);
    base[1] = other->pathState.y + base[1] - data->pathState.y;
    PathMove(&data->pathState, base[0], data->props.width);
    data->pathState.y += base[1];
    if (data->pathState.y >= data->pathState.groundY) {
        data->pathState.y = data->pathState.groundY;
    }
    if (D_8007C788[0].unk0 & 8) {
        data->props.rot[0].speed -= 8;
    } else if (D_8007C788[0].unk0 & 4) {
        data->props.rot[0].speed += 8;
    }
    if (data->props.rot[0].speed < 0) {
        holder->unk160[8] = 1;
    } else if (data->props.rot[0].speed > 0) {
        holder->unk160[8] = -1;
    } else if (data->props.rot[0].angle == data->props.rot[0].target) {
        holder->unk160[8] = 0;
    }
    if (holder->props.unk44 != 0xC && holder->props.unk44 != 0x1F) {
        holder->props.unk44 = 0x1F;
        func_8004F5F4(2, 0x3FFF, func_80034920(&holder->unkF8), 1);
    }
    value = func_8002AA9C(&holder->pathState, &data->pathState.x);
    holder->props.velocity[0].speed = value;
    holder->props.velocity[0].targetSpeed = value;
    delta = data->pathState.y - holder->pathState.y;
    holder->props.velocity[2].speed = 0;
    holder->props.velocity[2].targetSpeed = 0;
    holder->props.velocity[0].unkC = 0;
    holder->props.velocity[1].unkC = 0;
    holder->props.velocity[2].unkC = 0;
    holder->props.velocity[0].unk10 = 0;
    holder->props.velocity[1].unk10 = 0;
    holder->props.velocity[2].unk10 = 0;
    holder->props.unkAC = 0;
    holder->props.velocity[1].speed = delta;
    holder->props.velocity[1].targetSpeed = delta;
    holder->props.flags &= 0xE7FFFFFF;
}
