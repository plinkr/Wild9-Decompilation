// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "prim.h"

void func_80032018(POLY_FT4* prim, func_80026B20_Frame* frame, s32 otz) {
    u32* ot;

    prim->x0 += frame->x0;
    prim->x1 = prim->x0 + frame->u1 - frame->u0;
    prim->x2 = prim->x0;
    prim->x3 = prim->x0 + frame->u1 - frame->u0;
    prim->y0 += frame->y0;
    prim->y1 = prim->y0;
    prim->y2 = prim->y0 + frame->v1 - frame->v0;
    prim->y3 = prim->y0 + frame->v1 - frame->v0;
    setRGBC0(prim, 0x2D000000);
    copyUV0Clut(prim, frame);
    copyUV1TPage(prim, frame);
    prim->v1 = frame->v0;
    prim->u2 = frame->u0;
    prim->v2 = frame->v1;
    copyUV3(prim, &frame->u1);
    ot = D_800779A4[0];
    prim->tag = ot[otz] | 0x09000000;
    ot[otz] = (u32)prim & 0xFFFFFF;
}
