// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

// Rotates rows 1 and 2 of m about the x axis.
static inline void rotX(MATRIX* m, s32 angle) {
    s32 sc;
    s32 a;
    s16 b;
    s32 s;
    s32 c;
    s32 m10c, m20s, m10s, m20c;
    s32 m11c, m21s, m11s, m21c;
    s32 m12c, m22s, m12s, m22c;

    angle &= 0xFFF;
    if (angle != 0) {
        sc = D_8006FE08[angle];
        s = sc >> 16;
        c = (s16)sc;
        a = m->m[1][0];
        b = m->m[2][0];
        m10c = a * c;
        m20s = b * s;
        m10s = a * s;
        m20c = b * c;
        a = m->m[1][1];
        b = m->m[2][1];
        m11c = a * c;
        m21s = b * s;
        m11s = a * s;
        m21c = b * c;
        a = m->m[1][2];
        b = m->m[2][2];
        m12c = a * c;
        m22s = b * s;
        m12s = a * s;
        m22c = b * c;
        m->m[1][0] = (m10c - m20s) >> 12;
        m->m[2][0] = (m10s + m20c) >> 12;
        m->m[1][1] = (m11c - m21s) >> 12;
        m->m[2][1] = (m11s + m21c) >> 12;
        m->m[1][2] = (m12c - m22s) >> 12;
        m->m[2][2] = (m12s + m22c) >> 12;
    }
}

// Rotates rows 0 and 2 of m about the y axis.
static inline void rotY(MATRIX* m, s32 angle) {
    s32 sc;
    s32 a;
    s16 b;
    s32 s;
    s32 c;
    s32 m00c, m20s, m20c, m00s;
    s32 m01c, m21s, m21c, m01s;
    s32 m02c, m22s, m22c, m02s;

    angle &= 0xFFF;
    if (angle != 0) {
        sc = D_8006FE08[angle];
        s = sc >> 16;
        c = (s16)sc;
        a = m->m[0][0];
        b = m->m[2][0];
        m00c = a * c;
        m20s = b * s;
        m20c = b * c;
        m00s = a * s;
        a = m->m[0][1];
        b = m->m[2][1];
        m01c = a * c;
        m21s = b * s;
        m21c = b * c;
        m01s = a * s;
        a = m->m[0][2];
        b = m->m[2][2];
        m02c = a * c;
        m22s = b * s;
        m22c = b * c;
        m02s = a * s;
        m->m[0][0] = (m00c + m20s) >> 12;
        m->m[2][0] = (m20c - m00s) >> 12;
        m->m[0][1] = (m01c + m21s) >> 12;
        m->m[2][1] = (m21c - m01s) >> 12;
        m->m[0][2] = (m02c + m22s) >> 12;
        m->m[2][2] = (m22c - m02s) >> 12;
    }
}

// Rotates rows 0 and 1 of m about the z axis.
static inline void rotZ(MATRIX* m, s32 angle) {
    s32 sc;
    s32 a;
    s16 b;
    s32 s;
    s32 c;
    s32 m00c, m10s, m00s, m10c;
    s32 m01c, m11s, m01s, m11c;
    s32 m02c, m12s, m02s, m12c;

    angle &= 0xFFF;
    if (angle != 0) {
        sc = D_8006FE08[angle];
        s = sc >> 16;
        c = (s16)sc;
        a = m->m[0][0];
        b = m->m[1][0];
        m00c = a * c;
        m10s = b * s;
        m00s = a * s;
        m10c = b * c;
        a = m->m[0][1];
        b = m->m[1][1];
        m01c = a * c;
        m11s = b * s;
        m01s = a * s;
        m11c = b * c;
        a = m->m[0][2];
        b = m->m[1][2];
        m02c = a * c;
        m12s = b * s;
        m02s = a * s;
        m12c = b * c;
        m->m[0][0] = (m00c - m10s) >> 12;
        m->m[1][0] = (m00s + m10c) >> 12;
        m->m[0][1] = (m01c - m11s) >> 12;
        m->m[1][1] = (m01s + m11c) >> 12;
        m->m[0][2] = (m02c - m12s) >> 12;
        m->m[1][2] = (m02s + m12c) >> 12;
    }
}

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
        rotZ(&m, z);
        rotY(&m, y);
        rotX(&m, x);
        rotY(&m, y2);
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
