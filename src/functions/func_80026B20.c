// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "gte.h"

#define FUNC_80026B20_llir_sf0() GTE_CMD(0x4A43E012)

#define FUNC_80026B20_strgb(r0)                                                \
    __asm__ volatile("move $12,%0\n\t"                                         \
                     "swc2 $22,0($12)"                                         \
                     :                                                         \
                     : "r"(r0)                                                 \
                     : "$12", "memory")

#define FUNC_80026B20_CAM ((MATRIX*)D_80077BA4)

s32 func_80026B20(D_800278E0_Sprite* obj, MATRIX* m, func_80026B20_Prim* prim) {
    MATRIX tm;
    SVECTOR v;
    VECTOR a;
    VECTOR b;
    SVECTOR q[4];
    s32 otz;
    func_80026B20_Frame* frame;
    u32* ot;
    u8 t;

    if (obj->unk18 == NULL) {
        return 0;
    }
    frame = &obj->unk18->frames[obj->unkD];
    if (prim == NULL) {
        prim = func_8001E920(0x28);
        if (prim == NULL) {
            return 0;
        }
        func_8001EBF8(prim);
    }
    if (obj->unkC & 4) {
        if (obj->unkC & 0x40) {
            func_800268E0(m, 4, obj->unk4 << 4, obj->unk6 << 4);
        } else if (obj->unk4 != 0x100) {
            func_800268E0(m, 3, obj->unk4 << 4, 0);
        }
        gte_SetRotMatrix(m);
        m->t[2] = D_80081274;
        gte_SetTransMatrix(m);
        q[2].vx = q[0].vx = frame->x0;
        q[1].vx = q[3].vx = frame->x1;
        q[1].vy = q[0].vy = frame->y0;
        q[2].vy = q[3].vy = frame->y1;
        q[0].vz = 0;
        q[1].vz = 0;
        q[2].vz = 0;
        q[3].vz = 0;
        gte_ldv3(&q[0], &q[1], &q[2]);
        gte_rtpt();
        gte_stsxy3(&prim->xy0, &prim->xy1, &prim->xy2);
        gte_ldv0(&q[3]);
        gte_rtps();
        gte_stsxy(&prim->xy3);
        *(s32*)&prim->r0 = obj->unk8.word;
        otz = 2;
    } else {
        a.vx = m->t[0] >> 15;
        a.vy = m->t[1] >> 15;
        a.vz = m->t[2] >> 15;
        gte_ldlvl(&a);
        FUNC_80026B20_llir_sf0();
        b.vx = m->t[0] & 0x7FFF;
        b.vy = m->t[1] & 0x7FFF;
        b.vz = m->t[2] & 0x7FFF;
        gte_stlvnl(&a);
        gte_ldlvl(&b);
        gte_llir();
        a.vx <<= 3;
        a.vy <<= 3;
        a.vz <<= 3;
        gte_stlvnl(&b);
        a.vx += b.vx;
        a.vy += b.vy;
        a.vz += b.vz;
        if (obj->unkC & 8) {
            v.vx = m->m[0][0];
            v.vy = m->m[1][0];
            v.vz = m->m[2][0];
            gte_ldv0(&v);
            gte_llv0();
            v.vx = m->m[0][1];
            v.vy = m->m[1][1];
            v.vz = m->m[2][1];
            gte_stclmv(&tm.m[0][0]);
            gte_ldv0(&v);
            gte_llv0();
            v.vx = m->m[0][2];
            v.vy = m->m[1][2];
            v.vz = m->m[2][2];
            a.vx += FUNC_80026B20_CAM->t[0];
            gte_stclmv(&tm.m[0][1]);
            gte_ldv0(&v);
            gte_llv0();
            a.vy += FUNC_80026B20_CAM->t[1];
            a.vz += FUNC_80026B20_CAM->t[2];
            gte_stclmv(&tm.m[0][2]);
            gte_SetTransVector(&a);
            if (obj->unk4 != 0x100) {
                func_800268E0(&tm, 3, obj->unk4 << 4, 0);
            }
            gte_SetRotMatrix(&tm);
        } else {
            a.vx += FUNC_80026B20_CAM->t[0];
            a.vy += FUNC_80026B20_CAM->t[1];
            a.vz += FUNC_80026B20_CAM->t[2];
            gte_SetTransVector(&a);
            if (obj->unkC & 0x40) {
                func_800268E0(m, 4, obj->unk4 << 4, obj->unk6 << 4);
            } else if (obj->unk4 != 0x100) {
                func_800268E0(m, 3, obj->unk4 << 4, 0);
            }
            gte_SetRotMatrix(m);
        }
        q[2].vx = q[0].vx = frame->x0 << 4;
        q[1].vx = q[3].vx = frame->x1 << 4;
        q[1].vy = q[0].vy = frame->y0 << 4;
        q[2].vy = q[3].vy = frame->y1 << 4;
        q[0].vz = 0;
        q[1].vz = 0;
        q[2].vz = 0;
        q[3].vz = 0;
        gte_ldv3(&q[0], &q[1], &q[2]);
        gte_rtpt();
        gte_stsxy3(&prim->xy0, &prim->xy1, &prim->xy2);
        gte_ldv0(&q[3]);
        gte_rtps();
        gte_stsxy(&prim->xy3);
        gte_avsz4();
        gte_stotz(&otz);
        gte_ldrgb(&obj->unk8);
        gte_dpcs();
        FUNC_80026B20_strgb(&prim->r0);
        gte_stsxy(&obj->unk10);
    }
    if (otz >= 2 && otz <= D_8008126C) {
        *(u32*)&prim->u0 = *(u32*)&frame->u0;
        *(u32*)&prim->u1 = *(u32*)&frame->u1;
        prim->v1 = frame->v0;
        prim->u2 = frame->u0;
        prim->v2 = frame->v1;
        *(u16*)&prim->u3 = *(u16*)&frame->u1;
        if (obj->unkC & 1) {
            t = prim->u0;
            prim->u0 = prim->u1;
            prim->u1 = t;
            t = prim->u2;
            prim->u2 = prim->u3;
            prim->u3 = t;
        }
        if (frame->flags & 0x10) {
            prim->code = 0x2E;
        } else {
            prim->code = 0x2C;
        }
        D_80077B18++;
        // !FAKE: integer sum puts the scaled index first in the addu.
        ot = (u32*)((otz << 2) + (s32)D_800779A4);
        prim->tag = *ot | 0x09000000;
        *ot = (u32)prim & 0xFFFFFF;
        return 0x28;
    }
    return 0;
}
