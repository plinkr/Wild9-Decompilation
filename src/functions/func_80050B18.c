// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "camera.h"
#include "prim.h"
#include "gte.h"
#include "frame.h"
#include "heap.h"
#include "sprite_table.h"

// Draws `arg->unk0` POLY_FT4s between two polylines from `pos` to `to`, each
// displaced at random by func_800509E8.
void func_80050B18(s32* pos, s32* to, func_80050B18_Arg* arg) {
    SVECTOR a[33];
    SVECTOR b[33];
    VECTOR origin;
    s16 u[4];
    s16 v[4];
    s32 otz;
    POLY_FT4* prim;
    SpriteFrame* frame;
    u16 clut;
    u16 tpage;
    s32 i;
    u32* ot;
    SVECTOR* p;
    SVECTOR* q;
    // Each holds the last point, then the next one in the loop: as global
    // pseudos they get the ROM's $a1/$a3 (func_80051194's separate pointers
    // get $v0/$v1).
    SVECTOR* p1;
    SVECTOR* q1;

    if (g_SpriteTable[arg->unk8].sheet == NULL) {
        return;
    }
    prim = HeapAllocTop(arg->unk0 * sizeof(POLY_FT4));
    if (prim == NULL) {
        return;
    }
    HeapFreeDeferred(prim);
    p = a;
    p1 = &p[arg->unk0];
    p[0].vx = 0;
    p[0].vy = 0;
    p[0].vz = 0;
    p1->vx = (to[0] - pos[0]) >> 12;
    p1->vy = (to[1] - pos[1]) >> 12;
    p1->vz = (to[2] - pos[2]) >> 12;
    func_800509E8(p, arg->unk2, 0, arg->unk0);
    q = b;
    q1 = &q[arg->unk0];
    q[0].vx = 0;
    q[0].vy = 0;
    q[0].vz = 0;
    q1->vx = (to[0] - pos[0]) >> 12;
    q1->vy = (to[1] - pos[1]) >> 12;
    q1->vz = (to[2] - pos[2]) >> 12;
    func_800509E8(q, arg->unk2, 0, arg->unk0);
    frame = &g_SpriteTable[arg->unk8].sheet->frames[0];
    u[0] = frame->u0;
    u[1] = frame->u1;
    v[0] = frame->v0;
    v[1] = frame->v1;
    clut = frame->clut;
    tpage = frame->tpage;
    origin.vx = pos[0] >> 12;
    origin.vy = pos[1] >> 12;
    origin.vz = pos[2] >> 12;
    gte_SetRotMatrix(g_CameraMatrix);
    func_80024240(&origin, &origin);
    origin.vx += g_CameraMatrix->t[0];
    origin.vy += g_CameraMatrix->t[1];
    origin.vz += g_CameraMatrix->t[2];
    gte_SetTransVector(&origin);
    for (i = 0; i < arg->unk0; i++) {
        p1 = p + 1;
        q1 = q + 1;
        gte_ldv3(p, p1, q);
        gte_rtpt();
        gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
        gte_ldv0(q1);
        gte_rtps();
        gte_stsxy(&prim->x3);
        gte_avsz4();
        gte_stotz(&otz);
        if (otz > 0) {
            prim->tpage = tpage;
            prim->clut = clut;
            prim->u0 = u[0];
            prim->v0 = v[0];
            prim->u1 = u[1];
            prim->v1 = v[0];
            prim->u2 = u[0];
            prim->v2 = v[1];
            prim->u3 = u[1];
            prim->v3 = v[1];
            setRGBC0(prim, arg->unk4);
            if (frame->flags & SPRITE_FRAME_SEMI_TRANS) {
                prim->code = 0x2E;
            } else {
                prim->code = 0x2C;
            }
            ot = g_CurOt;
            prim->tag = ot[otz] | 0x09000000;
            ot[otz] = (u32)prim & 0xFFFFFF;
            prim++;
        }
        p++;
        q++;
    }
}
