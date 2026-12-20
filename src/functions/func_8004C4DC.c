// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "path.h"

void func_8004C4DC(BeamTrail* trail, s32* src) {
    BeamTrailPoint* pt;
    s32 i;
    // One variable for both branches: the ROM keeps it in a1 in each.
    s32 cosine;

    for (i = trail->count - 1; i > 0; i--) {
        pt = &trail->points[(trail->first + i) & 0x1F];
        if (!(pt->unk0 & 2)) {
            s32 sc;
            s32 sine;

            PathMove(&pt->unk40, pt->unk1C[0], 0);
            pt->unk40.y += pt->unk1C[1];
            if (pt->unk40.y > pt->unk40.groundY) {
                pt->unk40.y = pt->unk40.groundY;
                if (pt->unk1C[1] > 0) {
                    pt->unk1C[1] = 0;
                }
            }
            if (pt->unk40.y < pt->unk40.ceilingY) {
                pt->unk40.y = pt->unk40.ceilingY;
                if (pt->unk1C[1] < 0) {
                    pt->unk1C[1] = 0;
                }
            }
            pt->unk30 += pt->unk1C[2];
            sc = D_8006FE08[pt->unk40.angle & 0xFFF];
            sine = sc >> 16;
            cosine = (s16)sc;
            pt->unk4[0] = pt->unk40.x + ((cosine * (pt->unk30 >> 6)) >> 6);
            pt->unk4[1] = pt->unk40.y;
            pt->unk4[2] = pt->unk40.z - ((sine * (pt->unk30 >> 6)) >> 6);
            pt->unk10[0] =
                (cosine * (pt->unk3C >> 6) + sine * (pt->unk34 >> 6)) >> 6;
            pt->unk10[2] =
                (-sine * (pt->unk3C >> 6) + cosine * (pt->unk34 >> 6)) >> 6;
        } else {
            if (trail->heldAngle != 0x7FFF && i < 20) {
                s32 sc;
                s32 sine;

                sc = D_8006FE08[trail->heldAngle & 0xFFF];
                sine = sc >> 16;
                cosine = (s16)sc;
                pt->unk4[0] -= ((trail->heldSpeed >> 6) * sine) >> 6;
                pt->unk4[1] += trail->heldSpeedY;
                pt->unk4[2] -= ((trail->heldSpeed >> 6) * cosine) >> 6;
            }
            pt->unk4[0] += pt->unk1C[0];
            pt->unk4[1] += pt->unk1C[1];
            pt->unk4[2] += pt->unk1C[2];
            pt->unk10[0] = pt->unk34;
            pt->unk10[2] = pt->unk3C;
        }
        pt->unk34 += pt->unk34 >> 4;
        pt->unk10[1] += pt->unk10[1] >> 4;
        pt->unk3C += pt->unk3C >> 4;
        pt->unk1C[0] -= pt->unk1C[0] >> 4;
        pt->unk1C[1] -= pt->unk1C[1] >> 4;
        pt->unk1C[2] -= pt->unk1C[2] >> 4;
    }
    if (trail->count < 31) {
        trail->count++;
    } else {
        trail->first++;
    }
    i = (trail->first + trail->count) & 0x1F;
    pt = &trail->points[i];
    PathStateCopy(&D_800777E0->pathState, &pt->unk40);
    pt->unk4[0] = src[0];
    pt->unk4[1] = src[1];
    pt->unk40.y = src[1];
    pt->unk40.height = 1;
    pt->unk40.unk3E = 0;
    pt->unk4[2] = src[2];
    pt->unk10[0] = src[3];
    pt->unk10[1] = src[4];
    pt->unk10[2] = src[5];
    pt->unk1C[0] = src[6];
    pt->unk1C[1] = src[7];
    pt->unk1C[2] = src[8];
    pt->unk0 = 0;
    pt->unk34 = pt->unk10[0];
    pt->unk3C = pt->unk10[2];
    pt->unk30 = 0;
}
