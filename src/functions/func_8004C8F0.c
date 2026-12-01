// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "gte.h"

// !FAKE: gte_rtpt that also clobbers $12-$15 (t4-t7): the loop counter
// only gets $s0 like the ROM when $t7 is not free across the GTE sequence.
#define func_8004C8F0_gte_rtpt()                                               \
    __asm__ volatile("nop\n\tnop\n\t.word 0x4A280030"                          \
                     :                                                         \
                     :                                                         \
                     : "$12", "$13", "$14", "$15")

// !FAKE: the object is read through casts of the parameter; a typed local
// copy of it swaps the two parameter moves of the prologue.

void func_8004C8F0(func_8004C8F0_Obj* arg0, s32 bright) {
    VECTOR col;
    VECTOR next;
    VECTOR dcol;
    VECTOR pos;
    SVECTOR v[4];
    s32 otz;
    func_80026B20_Sheet* map;
    POLY_GT4* prim;
    func_80026B20_Frame* tex;
    func_8004C8F0_Point* a;
    func_8004C8F0_Point* b;
    u32* ot;
    s32 count;
    s32 i;
    s32 n;
    s32 idx;
    s16 k;

    count = arg0->unk1;
    if (count <= 0) {
        return;
    }
    map = D_8007C8C0[arg0->unk2].obj;
    if (map == NULL) {
        return;
    }
    prim = func_8001E920(count * sizeof(POLY_GT4));
    if (prim == NULL) {
        return;
    }
    func_8001EBF8(prim);
    pos.vx = arg0->unk4[0] >> 12;
    pos.vy = arg0->unk4[1] >> 12;
    pos.vz = arg0->unk4[2] >> 12;
    gte_SetRotMatrix(D_80077BA4);
    func_80024240(&pos, &pos);
    pos.vx += D_80077BA4->t[0];
    pos.vy += D_80077BA4->t[1];
    pos.vz += D_80077BA4->t[2];
    gte_SetTransVector(&pos);
    col.vx = bright;
    col.vy = bright;
    col.vz = bright;
    if (D_8007B350.unk2E8 != 0) {
        dcol.vx = -bright / 64;
    } else {
        dcol.vx = 0;
    }
    dcol.vy = -col.vy / 32;
    dcol.vz = -col.vz / 32;
    i = 0;
    k = 0;
    for (n = arg0->unk1 - 1; n > 0; n--) {
        tex = &map->frames[k];
        k++;
        if (k >= map->unk4) {
            k = 0;
        }
        idx = arg0->unk0 + n;
        a = &arg0->unk1C[idx & 0x1F];
        b = &arg0->unk1C[(idx + 1) & 0x1F];
        if (i >= 16) {
            next.vx = col.vx - (col.vx >> 2);
            next.vy = col.vy - (col.vy >> 2);
            next.vz = col.vz - (col.vz >> 2);
            if (next.vx < 0) {
                next.vx = 0;
            }
            if (next.vy < 0) {
                next.vy = 0;
            }
            if (next.vz < 0) {
                next.vz = 0;
            }
        } else {
            next.vx = col.vx + dcol.vx;
            next.vy = col.vy + dcol.vy;
            next.vz = col.vz + dcol.vz;
        }
        v[0].vx = (a->unk4[0] - arg0->unk4[0] + a->unk10[0]) >> 12;
        v[0].vy = (a->unk4[1] - arg0->unk4[1] + a->unk10[1]) >> 12;
        v[0].vz = (a->unk4[2] - arg0->unk4[2] + a->unk10[2]) >> 12;
        v[1].vx = (b->unk4[0] - arg0->unk4[0] + b->unk10[0]) >> 12;
        v[1].vy = (b->unk4[1] - arg0->unk4[1] + b->unk10[1]) >> 12;
        v[1].vz = (b->unk4[2] - arg0->unk4[2] + b->unk10[2]) >> 12;
        v[2].vx = (a->unk4[0] - arg0->unk4[0] - a->unk10[0]) >> 12;
        v[2].vy = (a->unk4[1] - arg0->unk4[1] - a->unk10[1]) >> 12;
        v[2].vz = (a->unk4[2] - arg0->unk4[2] - a->unk10[2]) >> 12;
        v[3].vx = (b->unk4[0] - arg0->unk4[0] - b->unk10[0]) >> 12;
        v[3].vy = (b->unk4[1] - arg0->unk4[1] - b->unk10[1]) >> 12;
        v[3].vz = (b->unk4[2] - arg0->unk4[2] - b->unk10[2]) >> 12;
        gte_ldv3(&v[0], &v[1], &v[2]);
        func_8004C8F0_gte_rtpt();
        prim->code = 0x3E;
        prim->r0 = prim->r2 = col.vx;
        prim->g0 = prim->g2 = col.vy;
        prim->b0 = prim->b2 = col.vz;
        prim->r3 = prim->r1 = next.vx;
        prim->g3 = prim->g1 = next.vy;
        prim->b3 = prim->b1 = next.vz;
        *(s32*)&prim->u0 = *(s32*)&tex->u0;
        *(s32*)&prim->u1 = *(s32*)&tex->u1;
        prim->v1 = tex->v0;
        prim->u2 = tex->u0;
        prim->v2 = tex->v1;
        *(u16*)&prim->u3 = *(u16*)&tex->u1;
        gte_avsz3();
        gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
        gte_stotz(&otz);
        if (otz > 0 && otz < 0x1000) {
            gte_ldv0(&v[3]);
            gte_rtps();
            gte_stsxy(&prim->x3);
            ot = (u32*)((otz << 2) + (s32)D_800779A4);
            prim->tag = *ot | 0x0C000000;
            *ot = (u32)prim & 0xFFFFFF;
            prim++;
        }
        i++;
        col.vx = next.vx;
        col.vy = next.vy;
        col.vz = next.vz;
    }
}
