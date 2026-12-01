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

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} func_8004C8F0_Vector;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} func_8004C8F0_SVector;

typedef struct {
    u8 pad0[4];
    s32 pos[3]; /* 0x04 */
    s32 off[3]; /* 0x10 */
    u8 pad1C[0x64];
} func_8004C8F0_Point;

typedef struct {
    s8 head;    /* 0x00 */
    s8 count;   /* 0x01 */
    s16 index;  /* 0x02 */
    s32 pos[3]; /* 0x04 */
    u8 pad10[0xC];
    func_8004C8F0_Point pts[32]; /* 0x1C */
} func_8004C8F0_Obj;

typedef struct {
    u8 u0;
    u8 v0;
    u16 clut;
    u8 u1;
    u8 v1;
    u16 tpage;
    u8 pad8[0x14];
} func_8004C8F0_Tex;

typedef struct {
    u8 pad0[4];
    s32 count; /* 0x04 */
    u8 pad8[0xC];
    func_8004C8F0_Tex tex[1]; /* 0x14 */
} func_8004C8F0_Map;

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
    u8 r1;
    u8 g1;
    u8 b1;
    u8 pad1;
    s16 x1;
    s16 y1;
    u8 u1;
    u8 v1;
    u16 tpage;
    u8 r2;
    u8 g2;
    u8 b2;
    u8 pad2;
    s16 x2;
    s16 y2;
    u8 u2;
    u8 v2;
    u16 pad3;
    u8 r3;
    u8 g3;
    u8 b3;
    u8 pad4;
    s16 x3;
    s16 y3;
    u8 u3;
    u8 v3;
    u16 pad5;
} func_8004C8F0_Prim;

// !FAKE: the object is read through casts of the parameter; a typed local
// copy of it swaps the two parameter moves of the prologue.
#define OBJ ((func_8004C8F0_Obj*)arg0)

void func_8004C8F0(void* arg0, s32 bright) {
    func_8004C8F0_Vector col;
    func_8004C8F0_Vector next;
    func_8004C8F0_Vector dcol;
    func_8004C8F0_Vector pos;
    func_8004C8F0_SVector v[4];
    s32 otz;
    func_8004C8F0_Map* map;
    func_8004C8F0_Prim* prim;
    func_8004C8F0_Tex* tex;
    func_8004C8F0_Point* a;
    func_8004C8F0_Point* b;
    u32* ot;
    s32 count;
    s32 i;
    s32 n;
    s32 idx;
    s16 k;

    count = OBJ->count;
    if (count <= 0) {
        return;
    }
    map = D_8007C8C0[OBJ->index].obj;
    if (map == NULL) {
        return;
    }
    prim = func_8001E920(count * sizeof(func_8004C8F0_Prim));
    if (prim == NULL) {
        return;
    }
    func_8001EBF8(prim);
    pos.vx = OBJ->pos[0] >> 12;
    pos.vy = OBJ->pos[1] >> 12;
    pos.vz = OBJ->pos[2] >> 12;
    gte_SetRotMatrix(D_80077BA4);
    func_80024240(&pos, &pos);
    pos.vx += ((s32*)D_80077BA4)[5];
    pos.vy += ((s32*)D_80077BA4)[6];
    pos.vz += ((s32*)D_80077BA4)[7];
    gte_SetTransVector(&pos);
    col.vx = bright;
    col.vy = bright;
    col.vz = bright;
    if (D_8007B638[0] != 0) {
        dcol.vx = -bright / 64;
    } else {
        dcol.vx = 0;
    }
    dcol.vy = -col.vy / 32;
    dcol.vz = -col.vz / 32;
    i = 0;
    k = 0;
    for (n = OBJ->count - 1; n > 0; n--) {
        tex = &map->tex[k];
        k++;
        if (k >= map->count) {
            k = 0;
        }
        idx = OBJ->head + n;
        a = &OBJ->pts[idx & 0x1F];
        b = &OBJ->pts[(idx + 1) & 0x1F];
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
        v[0].vx = (a->pos[0] - OBJ->pos[0] + a->off[0]) >> 12;
        v[0].vy = (a->pos[1] - OBJ->pos[1] + a->off[1]) >> 12;
        v[0].vz = (a->pos[2] - OBJ->pos[2] + a->off[2]) >> 12;
        v[1].vx = (b->pos[0] - OBJ->pos[0] + b->off[0]) >> 12;
        v[1].vy = (b->pos[1] - OBJ->pos[1] + b->off[1]) >> 12;
        v[1].vz = (b->pos[2] - OBJ->pos[2] + b->off[2]) >> 12;
        v[2].vx = (a->pos[0] - OBJ->pos[0] - a->off[0]) >> 12;
        v[2].vy = (a->pos[1] - OBJ->pos[1] - a->off[1]) >> 12;
        v[2].vz = (a->pos[2] - OBJ->pos[2] - a->off[2]) >> 12;
        v[3].vx = (b->pos[0] - OBJ->pos[0] - b->off[0]) >> 12;
        v[3].vy = (b->pos[1] - OBJ->pos[1] - b->off[1]) >> 12;
        v[3].vz = (b->pos[2] - OBJ->pos[2] - b->off[2]) >> 12;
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

#undef OBJ
