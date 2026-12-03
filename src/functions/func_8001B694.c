// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"
#include "rotate.h"

// Places the entity: position from its animation state plus the motion
// offsets and, when flag 0x20 is set, its matrix: the scale `unkEA` rotated
// about z, y and x by the angles `unkBE`, then about y again by the animation
// angle (flag 0x400).
void func_8001B694(Entity* ent) {
    MATRIX m;
    EntityData* data = ent->data;
    s32 flags = data->unk190.unk0;
    s16 x;
    s16 y;
    s16 z;
    s16 y2 = 0;

    if (flags & 0x80) {
        x = data->unk190.unkBE[0].unk2;
        y = data->unk190.unkBE[1].unk2 + data->unk190.unk46;
        z = data->unk190.unkBE[2].unk2;
        if (flags & 0x400) {
            y2 = data->unk2CC.unk34;
        }
        if (flags & 0x200) {
            x += data->unk190.unk10E;
        }
    } else {
        x = data->unk190.unkBE[0].unk2;
        y = data->unk190.unkBE[1].unk2;
        z = data->unk190.unkBE[2].unk2;
    }
    ent->unk18.t[0] = data->unk2CC.unk20 + data->unk190.unk4C[0].unk1C;
    ent->unk18.t[1] = data->unk2CC.unk24 + data->unk190.unk4C[1].unk1C;
    ent->unk18.t[2] = data->unk2CC.unk28 + data->unk190.unk4C[2].unk1C;
    if (data->unk190.unk0 & 0x20) {
        m.m[0][0] = data->unk190.unkEA[0] << 4;
        m.m[0][1] = 0;
        m.m[0][2] = 0;
        m.m[1][0] = 0;
        m.m[1][1] = data->unk190.unkEA[1] << 4;
        m.m[1][2] = 0;
        m.m[2][0] = 0;
        m.m[2][1] = 0;
        m.m[2][2] = data->unk190.unkEA[2] << 4;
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
