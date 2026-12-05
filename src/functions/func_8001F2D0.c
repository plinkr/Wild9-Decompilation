// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "prim.h"

void func_8001F2D0(void) {
    func_80026B20_Sheet* sheet;
    func_80026B20_Frame* frame;
    POLY_FT4* poly;
    POLY_F4* bar;

    sheet = D_8007C8C0[43].obj;
    if (sheet == NULL) {
        return;
    }
    poly = &D_8007B1B8->unk8[D_80077560];
    poly->x0 = D_80081258.unk4 - D_8007B1B8->unk2;
    poly->y0 = D_80081258.unk6 - D_8007B1B8->unk2;
    poly->x1 = D_80081258.unk4 + D_8007B1B8->unk2;
    poly->y1 = D_80081258.unk6 - D_8007B1B8->unk2;
    poly->x2 = D_80081258.unk4 - D_8007B1B8->unk2;
    poly->y2 = D_80081258.unk6 + D_8007B1B8->unk2;
    poly->x3 = D_80081258.unk4 + D_8007B1B8->unk2;
    poly->y3 = D_80081258.unk6 + D_8007B1B8->unk2;
    poly->r0 = 0x80;
    poly->g0 = 0x80;
    poly->b0 = 0x80;
    frame = sheet->frames;
    poly->tpage = frame->tpage;
    poly->clut = frame->clut;
    poly->u0 = frame->u0;
    poly->v0 = frame->v0;
    poly->u1 = frame->u1;
    poly->v1 = frame->v0;
    poly->u2 = frame->u0;
    poly->v2 = frame->v1;
    poly->u3 = frame->u1;
    poly->v3 = frame->v1;
    poly->code = 0x2E;
    addPrimLen(D_800779A4, poly, 9);

    if (D_80077560) {
        bar = D_8007B1B8->unk58[0];
    } else {
        bar = D_8007B1B8->unk58[1];
    }
    if (poly->x0 > 0) {
        bar->r0 = 0;
        bar->g0 = 0;
        bar->b0 = 0;
        bar->x0 = bar->x2 = 0;
        bar->y0 = bar->y1 = 0;
        bar->x1 = bar->x3 = poly->x0 + 1;
        bar->y2 = bar->y3 = D_80081258.unk2;
        bar->code = 0x28;
        addPrimLen(D_800779A4, bar, 5);
        bar++;
    }
    if (poly->x1 < D_80081258.unk0) {
        bar->r0 = 0;
        bar->g0 = 0;
        bar->b0 = 0;
        bar->x0 = bar->x2 = poly->x1;
        bar->y0 = bar->y1 = 0;
        bar->x1 = bar->x3 = D_80081258.unk0;
        bar->y2 = bar->y3 = D_80081258.unk2;
        bar->code = 0x28;
        addPrimLen(D_800779A4, bar, 5);
        bar++;
    }
    if (poly->y0 > 0) {
        bar->r0 = 0;
        bar->g0 = 0;
        bar->b0 = 0;
        bar->x0 = bar->x2 = poly->x0;
        bar->x1 = bar->x3 = poly->x1;
        bar->y0 = bar->y1 = 0;
        bar->y2 = bar->y3 = poly->y0 + 1;
        bar->code = 0x28;
        addPrimLen(D_800779A4, bar, 5);
        bar++;
    }
    if (poly->y2 < D_80081258.unk2) {
        bar->r0 = 0;
        bar->g0 = 0;
        bar->b0 = 0;
        bar->x0 = bar->x2 = poly->x0;
        bar->x1 = bar->x3 = poly->x1;
        bar->y0 = bar->y1 = poly->y2;
        bar->y2 = bar->y3 = D_80081258.unk2;
        bar->code = 0x28;
        addPrimLen(D_800779A4, bar, 5);
    }
}
