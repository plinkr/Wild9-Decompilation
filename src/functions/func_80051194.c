// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "camera.h"
#include "prim.h"
#include "gte.h"
#include "frame.h"
#include "heap.h"
#include "rng.h"
#include "sprite_table.h"

void func_80051194(func_80051194_Obj* obj, s32* from, s32* to) {
    VECTOR pos;
    VECTOR diff;
    s16 u[4];
    s16 v[4];
    VECTOR col;
    VECTOR dcol;
    s32 otz;
    POLY_FT4* prim;
    SpriteFrame* frame;
    u16 clut;
    u16 tpage;
    s32 i;
    s32 r;
    u32* ot;
    SVECTOR* pt;
    SVECTOR* tg;
    func_80051194_Vel* vel;
    SVECTOR* a;
    SVECTOR* b;
    SVECTOR* a1;
    SVECTOR* b1;

    if (g_SpriteTable[16].sheet == NULL) {
        return;
    }
    prim = HeapAllocTop(0x280);
    if (prim == NULL) {
        return;
    }
    HeapFreeDeferred(prim);
    obj->tgt[16].vx = (to[0] - from[0]) >> 12;
    obj->tgt[16].vy = (to[1] - from[1]) >> 12;
    obj->tgt[16].vz = (to[2] - from[2]) >> 12;
    obj->pts[16].vx = obj->tgt[16].vx;
    obj->pts[16].vy = obj->tgt[16].vy;
    obj->pts[16].vz = obj->tgt[16].vz;
    if (obj->timer <= 0) {
        obj->timer = obj->reload;
        obj->pos[0] = from[0] >> 12;
        obj->pos[1] = from[1] >> 12;
        obj->pos[2] = from[2] >> 12;
        obj->tgt[0].vx = 0;
        obj->tgt[0].vy = 0;
        obj->tgt[0].vz = 0;
        func_800509E8(obj->tgt, 500, 0, 16);
    } else {
        obj->timer--;
    }
    pt = obj->pts;
    tg = obj->tgt;
    vel = obj->vel;
    for (i = 0; i < 17; i++) {
        diff.vx = tg->vx - pt->vx;
        diff.vy = tg->vy - pt->vy;
        diff.vz = tg->vz - pt->vz;
        if (vel->vx < diff.vx) {
            vel->vx += obj->unk0;
            if (obj->unk0 < vel->vx) {
                vel->vx = obj->unk0;
            }
        } else if (diff.vx < vel->vx) {
            vel->vx -= obj->unk0;
            if (vel->vx < -obj->unk0) {
                vel->vx = -obj->unk0;
            }
        }
        if (vel->vy < diff.vy) {
            vel->vy += obj->unk0;
            if (obj->unk0 < vel->vy) {
                vel->vy = obj->unk0;
            }
        } else if (diff.vy < vel->vy) {
            vel->vy -= obj->unk0;
            if (vel->vy < -obj->unk0) {
                vel->vy = -obj->unk0;
            }
        }
        if (vel->vz < diff.vz) {
            vel->vz += obj->unk0;
            if (obj->unk0 < vel->vz) {
                vel->vz = obj->unk0;
            }
        } else if (diff.vz < vel->vz) {
            vel->vz -= obj->unk0;
            if (vel->vz < -obj->unk0) {
                vel->vz = -obj->unk0;
            }
        }
        pt->vx += vel->vx;
        pt->vy += vel->vy;
        pt->vz += vel->vz;
        pt++;
        tg++;
        vel++;
    }
    frame = &g_SpriteTable[16].sheet->frames[3];
    u[0] = frame->u0;
    u[1] = frame->u1;
    v[0] = frame->v0;
    v[1] = frame->v1;
    clut = frame->clut;
    tpage = frame->tpage;
    pos.vx = obj->pos[0];
    pos.vy = obj->pos[1];
    pos.vz = obj->pos[2];
    gte_SetRotMatrix(g_CameraMatrix);
    func_80024240(&pos, &pos);
    pos.vx += g_CameraMatrix->t[0];
    pos.vy += g_CameraMatrix->t[1];
    pos.vz += g_CameraMatrix->t[2];
    gte_SetTransVector(&pos);
    col.vx = 0;
    col.vy = 0x80;
    col.vz = 0x40;
    dcol.vx = 0xC;
    dcol.vy = -8;
    dcol.vz = -4;
    // The strip loop of func_80050B18, copied with both pointers on one array.
    a = obj->pts;
    b = obj->pts;
    for (i = 0; i < 16; i++) {
        // Both next addresses before the loads, as the ROM computes them.
        a1 = a + 1;
        b1 = b + 1;
        gte_ldv3(a, a1, b);
        gte_rtpt();
        gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
        gte_ldv0(b1);
        gte_rtps();
        gte_stsxy(&prim->x3);
        gte_avsz4();
        gte_stotz(&otz);
        if (otz > 0) {
            prim->tpage = tpage;
            prim->clut = clut;
            prim->x2 += 4;
            prim->y2 += 4;
            prim->x3 += 4;
            prim->y3 += 4;
            prim->u0 = u[0];
            prim->v0 = v[0];
            prim->u1 = u[1];
            prim->v1 = v[0];
            prim->u2 = u[0];
            prim->v2 = v[1];
            prim->u3 = u[1];
            prim->v3 = v[1];
            setRGBC0(prim, col.vx | (col.vy << 8) | (col.vz << 16));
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
        col.vx += dcol.vx;
        col.vy += dcol.vy;
        col.vz += dcol.vz;
        a++;
        b++;
    }
    r = RngNext();
    if (!(r & 0x300)) {
        r &= 0xF;
        pos.vx = (obj->pos[0] + obj->pts[r].vx) << 12;
        pos.vy = (obj->pos[1] + obj->pts[r].vy) << 12;
        pos.vz = (obj->pos[2] + obj->pts[r].vz) << 12;
        func_8005103C(&pos);
    }
}
