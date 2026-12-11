// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "rotate.h"
#include "heap.h"

// Draws sprite sheet D_8007C8C0[29] (grey 0x30) for every object with flag
// 0x40 in pathState.flags, scaled by props.unk138/unk13A less an eighth of the
// height between pathState.groundY and pathState.y, turned by two angles, into
// a POLY_FT4 buffer filled from its end.
void func_8002639C(void) {
    MATRIX m;
    D_800278E0_Sprite obj;
    MATRIX cam;
    MATRIX* saved;
    u8* buf;
    u8* p;
    s32 list;
    Entity* ent;
    EntityData* data;
    s32 top;
    s32 d;
    s32 sx;
    s32 sy;
    s16 x;
    s16 y;

    saved = g_CameraMatrix;
    g_CameraMatrix = &cam;
    cam = *saved;
    buf = HeapAllocTop(D_800778AC * sizeof(POLY_FT4));
    if (buf == NULL) {
        return;
    }
    p = buf + (D_800778AC - 1) * sizeof(POLY_FT4);
    for (list = 0; list < 15; list++) {
        for (ent = g_EntityLists[list]; ent != NULL; ent = ent->next) {
            data = ent->data;
            if (!(data->pathState.flags.half[0] & 0x40) ||
                data->pathState.surface == 9) {
                continue;
            }
            if (data->props.flags & 0x80000) {
                top = data->pathState.y >> 12;
            } else {
                top = data->pathState.groundY >> 12;
            }
            d = (top - (data->pathState.y >> 12)) >> 3;
            sx = (data->props.unk138 - d) << 4;
            sy = (data->props.unk13A - d) << 4;
            if (sx <= 0 || sy <= 0) {
                continue;
            }
            obj.unk4 = 0x100;
            obj.unkC = 8;
            obj.unk8.c.r = 0x30;
            obj.unk8.c.g = 0x30;
            obj.unk8.c.b = 0x30;
            obj.unkD = 0;
            m.m[0][0] = sx;
            m.m[1][0] = 0;
            m.m[2][0] = 0;
            m.m[0][1] = 0;
            m.m[1][1] = sy;
            m.m[2][1] = 0;
            m.m[0][2] = 0;
            m.m[1][2] = 0;
            m.m[2][2] = 0x1000;
            m.pad = 0;
            obj.unk18 = D_8007C8C0[29].obj;

            x = 0x400;
            if (data->props.unk45 == 1) {
                x += data->props.slope;
            } else {
                x -= data->props.slope;
            }
            ROT_X(m, x);

            y = data->props.rot[1].angle + data->props.unk46;
            if (data->props.flags & 0x400) {
                y += data->pathState.angle;
            }
            ROT_Y(m, y);

            m.t[0] = ent->matrix.t[0] >> 12;
            m.t[1] = top - 0x10;
            m.t[2] = ent->matrix.t[2] >> 12;
            p -= func_80026B20(&obj, &m, (POLY_FT4*)p);
        }
    }
    if (p == buf + (D_800778AC - 1) * sizeof(POLY_FT4)) {
        HeapFree(buf);
    } else {
        HeapFreeDeferred(HeapShrinkFront(buf, p));
    }
    g_CameraMatrix = saved;
}
