// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "gte.h"

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} func_80051194_Vector;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} func_80051194_SVector;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} func_80051194_Vel;

typedef struct {
    s16 accel;
    s16 pad2;
    s16 timer;
    s16 reload;
    s32 pos[3];
    func_80051194_SVector pts[17];
    func_80051194_SVector tgt[17];
    func_80051194_Vel vel[17];
} func_80051194_Obj;

typedef struct {
    u8 u0;
    u8 v0;
    u16 clut;
    u8 u1;
    u8 v1;
    u16 tpage;
    u16 x0;
    u16 y0;
    u16 x1;
    u16 y1;
    s32 flags;
} func_80051194_Frame;

typedef struct {
    u8 pad0[0x68];
    func_80051194_Frame frame;
} func_80051194_Global;

typedef struct {
    u32 tag;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    u16 clut;
    s16 x1;
    s16 y1;
    u8 u1;
    u8 v1;
    u16 tpage;
    s16 x2;
    s16 y2;
    u8 u2;
    u8 v2;
    u16 pad1;
    s16 x3;
    s16 y3;
    u8 u3;
    u8 v3;
    u16 pad2;
} func_80051194_Prim;

void func_80051194(func_80051194_Obj* obj, s32* from, s32* to) {
    func_80051194_Vector pos;
    func_80051194_Vector diff;
    s16 u[4];
    s16 v[4];
    func_80051194_Vector col;
    func_80051194_Vector dcol;
    s32 otz;
    func_80051194_Prim* prim;
    func_80051194_Frame* frame;
    u16 clut;
    u16 tpage;
    s32 i;
    s32 r;
    u32* ot;
    func_80051194_SVector* pt;
    func_80051194_SVector* tg;
    func_80051194_Vel* vel;
    func_80051194_SVector* a;
    func_80051194_SVector* b;
    func_80051194_SVector* a1;
    func_80051194_SVector* b1;

    if (D_8007C940[0] == NULL) {
        return;
    }
    prim = func_8001E920(0x280);
    if (prim == NULL) {
        return;
    }
    func_8001EBF8(prim);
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
            vel->vx += obj->accel;
            if (obj->accel < vel->vx) {
                vel->vx = obj->accel;
            }
        } else if (diff.vx < vel->vx) {
            vel->vx -= obj->accel;
            if (vel->vx < -obj->accel) {
                vel->vx = -obj->accel;
            }
        }
        if (vel->vy < diff.vy) {
            vel->vy += obj->accel;
            if (obj->accel < vel->vy) {
                vel->vy = obj->accel;
            }
        } else if (diff.vy < vel->vy) {
            vel->vy -= obj->accel;
            if (vel->vy < -obj->accel) {
                vel->vy = -obj->accel;
            }
        }
        if (vel->vz < diff.vz) {
            vel->vz += obj->accel;
            if (obj->accel < vel->vz) {
                vel->vz = obj->accel;
            }
        } else if (diff.vz < vel->vz) {
            vel->vz -= obj->accel;
            if (vel->vz < -obj->accel) {
                vel->vz = -obj->accel;
            }
        }
        pt->vx += vel->vx;
        pt->vy += vel->vy;
        pt->vz += vel->vz;
        pt++;
        tg++;
        vel++;
    }
    // !FAKE: reading D_8007C940 as an array element puts the %hi in $v0.
    frame = &((func_80051194_Global*)D_8007C940[0])->frame;
    u[0] = frame->u0;
    u[1] = frame->u1;
    v[0] = frame->v0;
    v[1] = frame->v1;
    clut = frame->clut;
    tpage = frame->tpage;
    pos.vx = obj->pos[0];
    pos.vy = obj->pos[1];
    pos.vz = obj->pos[2];
    gte_SetRotMatrix(D_80077BA4);
    func_80024240(&pos, &pos);
    pos.vx += ((s32*)D_80077BA4)[5];
    pos.vy += ((s32*)D_80077BA4)[6];
    pos.vz += ((s32*)D_80077BA4)[7];
    gte_SetTransVector(&pos);
    col.vx = 0;
    col.vy = 0x80;
    col.vz = 0x40;
    dcol.vx = 0xC;
    dcol.vy = -8;
    dcol.vz = -4;
    // !FAKE: two pointers walking the same array (the ROM keeps two registers).
    a = obj->pts;
    b = obj->pts;
    for (i = 0; i < 16; i++) {
        // !FAKE: both "next" addresses computed before the loads.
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
            *(s32*)&prim->r0 = col.vx | (col.vy << 8) | (col.vz << 16);
            if (frame->flags & 0x10) {
                prim->code = 0x2E;
            } else {
                prim->code = 0x2C;
            }
            // !FAKE: integer sum puts the scaled index first in the addu.
            ot = (u32*)((otz << 2) + (s32)D_800779A4);
            prim->tag = *ot | 0x09000000;
            *ot = (u32)prim & 0xFFFFFF;
            prim++;
        }
        col.vx += dcol.vx;
        col.vy += dcol.vy;
        col.vz += dcol.vz;
        a++;
        b++;
    }
    r = func_8001F7B4();
    if (!(r & 0x300)) {
        r &= 0xF;
        pos.vx = (obj->pos[0] + obj->pts[r].vx) << 12;
        pos.vy = (obj->pos[1] + obj->pts[r].vy) << 12;
        pos.vz = (obj->pos[2] + obj->pts[r].vz) << 12;
        func_8005103C(&pos);
    }
}
