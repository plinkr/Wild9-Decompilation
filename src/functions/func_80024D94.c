// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "gte.h"

// Sets `box` around `arg`'s offset rotated by the GTE rotation matrix (in two
// parts, the sign then the low 15 bits, with no fraction shift) plus `ent`'s
// translation, with `arg`'s half size scaled by `props.axisScale`.
void func_80024D94(Entity* ent, func_80025304_Arg* arg, CollisionBox* box) {
    VECTOR pos;
    VECTOR extent;
    VECTOR hi;
    VECTOR lo;
    MATRIX* m;
    EntityData* data;

    m = &ent->matrix;
    hi.vx = -(arg->unk4.byte[1] >> 7);
    hi.vy = -(arg->unk6.byte[1] >> 7);
    hi.vz = -(arg->unk8.byte[1] >> 7);
    gte_ldlvl(&hi);
    gte_rtir_sf0();
    lo.vx = arg->unk4.half & 0x7FFF;
    lo.vy = arg->unk6.half & 0x7FFF;
    lo.vz = arg->unk8.half & 0x7FFF;
    gte_stlvnl(&hi);
    gte_ldlvl(&lo);
    gte_rtir_sf0();
    hi.vx <<= 15;
    hi.vy <<= 15;
    hi.vz <<= 15;
    gte_stlvnl(&lo);
    hi.vx += lo.vx + m->t[0];
    hi.vy += lo.vy + m->t[1];
    hi.vz += lo.vz + m->t[2];
    pos.vx = hi.vx;
    pos.vy = hi.vy;
    pos.vz = hi.vz;

    data = ent->data;
    extent.vx = (arg->unkA * data->props.axisScale[0]) << 4;
    extent.vy = (arg->unkC * data->props.axisScale[1]) << 4;
    extent.vz = (arg->unkE * data->props.axisScale[2]) << 4;
    box->bounds.min[0] = pos.vx - extent.vx;
    box->bounds.min[1] = pos.vy - extent.vy;
    box->bounds.min[2] = pos.vz - extent.vz;
    box->bounds.max[0] = pos.vx + extent.vx;
    box->bounds.max[1] = pos.vy + extent.vy;
    box->bounds.max[2] = pos.vz + extent.vz;
    box->type = arg->unk0;
    box->unk5 = arg->unk1;
    box->unk6 = arg->unk2;
    box->unk7 = arg->unk3;
}
