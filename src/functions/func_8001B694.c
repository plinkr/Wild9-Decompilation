// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"
#include "rotate.h"

// Places the entity: position from its animation state plus the motion
// offsets and, when flag 0x20 is set, its matrix: the scale `axisScale` rotated
// about z, y and x by the angles `rot`, then about y again by the animation
// angle (flag 0x400).
void func_8001B694(Entity* ent) {
    MATRIX m;
    EntityData* data = ent->data;
    s32 flags = data->props.flags;
    s16 x;
    s16 y;
    s16 z;
    s16 y2 = 0;

    if (flags & 0x80) {
        x = data->props.rot[0].angle;
        y = data->props.rot[1].angle + data->props.unk46;
        z = data->props.rot[2].angle;
        if (flags & 0x400) {
            y2 = data->unk2CC.unk34;
        }
        if (flags & 0x200) {
            x += data->props.unk10E;
        }
    } else {
        x = data->props.rot[0].angle;
        y = data->props.rot[1].angle;
        z = data->props.rot[2].angle;
    }
    ent->unk18.t[0] = data->unk2CC.unk20 + data->props.velocity[0].unk1C;
    ent->unk18.t[1] = data->unk2CC.unk24 + data->props.velocity[1].unk1C;
    ent->unk18.t[2] = data->unk2CC.unk28 + data->props.velocity[2].unk1C;
    if (data->props.flags & 0x20) {
        m.m[0][0] = data->props.axisScale[0] << 4;
        m.m[0][1] = 0;
        m.m[0][2] = 0;
        m.m[1][0] = 0;
        m.m[1][1] = data->props.axisScale[1] << 4;
        m.m[1][2] = 0;
        m.m[2][0] = 0;
        m.m[2][1] = 0;
        m.m[2][2] = data->props.axisScale[2] << 4;
        ROT_Z(m, z);
        ROT_Y(m, y);
        ROT_X(m, x);
        ROT_Y(m, y2);
        ent->unk18.m[0][0] = m.m[0][0];
        ent->unk18.m[0][1] = m.m[0][1];
        ent->unk18.m[0][2] = m.m[0][2];
        ent->unk18.m[1][0] = m.m[1][0];
        ent->unk18.m[1][1] = m.m[1][1];
        ent->unk18.m[1][2] = m.m[1][2];
        ent->unk18.m[2][0] = m.m[2][0];
        ent->unk18.m[2][1] = m.m[2][1];
        ent->unk18.m[2][2] = m.m[2][2];
    }
}
