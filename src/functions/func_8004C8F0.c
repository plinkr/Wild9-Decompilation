// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "prim.h"
#include "gte.h"
#include "frame.h"
#include "heap.h"
#include "sprite_table.h"

void func_8004C8F0(BeamTrail* arg0, s32 bright) {
    VECTOR col;
    VECTOR next;
    VECTOR dcol;
    VECTOR pos;
    SVECTOR v[4];
    s32 otz;
    SpriteSheet* map;
    POLY_GT4* prim;
    SpriteFrame* tex;
    BeamTrailPoint* a;
    BeamTrailPoint* b;
    u32* ot;
    s32 count;
    s32 i;
    s32 n;
    s32 idx;
    s16 k;

    count = arg0->count;
    if (count <= 0) {
        return;
    }
    map = g_SpriteTable[arg0->spriteSlot].sheet;
    if (map == NULL) {
        return;
    }
    prim = HeapAllocTop(count * sizeof(POLY_GT4));
    if (prim == NULL) {
        return;
    }
    HeapFreeDeferred(prim);
    pos.vx = arg0->origin[0] >> 12;
    pos.vy = arg0->origin[1] >> 12;
    pos.vz = arg0->origin[2] >> 12;
    gte_SetRotMatrix(g_CameraMatrix);
    func_80024240(&pos, &pos);
    pos.vx += g_CameraMatrix->t[0];
    pos.vy += g_CameraMatrix->t[1];
    pos.vz += g_CameraMatrix->t[2];
    gte_SetTransVector(&pos);
    col.vx = bright;
    col.vy = bright;
    col.vz = bright;
    if (D_8007B350.vars.rigRedBeam != 0) {
        dcol.vx = -bright / 64;
    } else {
        dcol.vx = 0;
    }
    dcol.vy = -col.vy / 32;
    dcol.vz = -col.vz / 32;
    i = 0;
    k = 0;
    for (n = arg0->count - 1; n > 0; n--) {
        tex = &map->frames[k];
        k++;
        if (k >= map->frameCount) {
            k = 0;
        }
        idx = arg0->first + n;
        a = &arg0->points[idx & 0x1F];
        b = &arg0->points[(idx + 1) & 0x1F];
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
        v[0].vx = (a->unk4[0] - arg0->origin[0] + a->unk10[0]) >> 12;
        v[0].vy = (a->unk4[1] - arg0->origin[1] + a->unk10[1]) >> 12;
        v[0].vz = (a->unk4[2] - arg0->origin[2] + a->unk10[2]) >> 12;
        v[1].vx = (b->unk4[0] - arg0->origin[0] + b->unk10[0]) >> 12;
        v[1].vy = (b->unk4[1] - arg0->origin[1] + b->unk10[1]) >> 12;
        v[1].vz = (b->unk4[2] - arg0->origin[2] + b->unk10[2]) >> 12;
        v[2].vx = (a->unk4[0] - arg0->origin[0] - a->unk10[0]) >> 12;
        v[2].vy = (a->unk4[1] - arg0->origin[1] - a->unk10[1]) >> 12;
        v[2].vz = (a->unk4[2] - arg0->origin[2] - a->unk10[2]) >> 12;
        v[3].vx = (b->unk4[0] - arg0->origin[0] - b->unk10[0]) >> 12;
        v[3].vy = (b->unk4[1] - arg0->origin[1] - b->unk10[1]) >> 12;
        v[3].vz = (b->unk4[2] - arg0->origin[2] - b->unk10[2]) >> 12;
        gte_ldv3(&v[0], &v[1], &v[2]);
        gte_rtpt();
        prim->code = 0x3E;
        prim->r0 = prim->r2 = col.vx;
        prim->g0 = prim->g2 = col.vy;
        prim->b0 = prim->b2 = col.vz;
        prim->r3 = prim->r1 = next.vx;
        prim->g3 = prim->g1 = next.vy;
        prim->b3 = prim->b1 = next.vz;
        copyUV0Clut(prim, tex);
        copyUV1TPage(prim, tex);
        prim->v1 = tex->v0;
        prim->u2 = tex->u0;
        prim->v2 = tex->v1;
        copyUV3(prim, &tex->u1);
        gte_avsz3();
        gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
        gte_stotz(&otz);
        if (otz > 0 && otz < 0x1000) {
            gte_ldv0(&v[3]);
            gte_rtps();
            gte_stsxy(&prim->x3);
            ot = g_CurOt;
            prim->tag = ot[otz] | 0x0C000000;
            ot[otz] = (u32)prim & 0xFFFFFF;
            prim++;
        }
        i++;
        col.vx = next.vx;
        col.vy = next.vy;
        col.vz = next.vz;
    }
}
