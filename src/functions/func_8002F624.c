// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "gte.h"
#include "prim.h"

void func_8002F624(func_8002EF38_Point* p0, func_8002EF38_Point* p1,
                   func_8002EF38_Point* p2, func_8002EF38_Point* p3,
                   func_8002F624_Prim* prim, func_8002F624_Style* style) {
    s32 value;
    u32* ot;

    gte_ldsxy3(p0->screen.sxy, p1->screen.sxy, p2->screen.sxy);
    gte_nclip();
    gte_stopz(&value);
    if (value <= 0) {
        return;
    }
    gte_ldsz4(p0->screen.sz, p1->screen.sz, p2->screen.sz, p3->screen.sz);
    gte_avsz4();
    gte_stotz(&value);
    if (value < D_80081258.unk10 || value > D_80081258.unk14) {
        return;
    }
    setSXY0(&prim->poly, p0->screen.sxy);
    setSXY1(&prim->poly, p1->screen.sxy);
    setSXY2(&prim->poly, p2->screen.sxy);
    setSXY3(&prim->poly, p3->screen.sxy);
    setRGBC0(&prim->poly, style->rgb[0]);
    setRGBP1(&prim->poly, style->rgb[1]);
    setRGBP2(&prim->poly, style->rgb[2]);
    setRGBP3(&prim->poly, style->rgb[3]);
    prim->poly.code = 0x3A;
    ot = DAT_800779A4[0];
    prim->poly.tag = ot[value] | 0x08000000;
    ot[value] = (u32)&prim->poly & 0xFFFFFF;
    setDrawTPage(&prim->tpage, 1, 1, style->tpage);
    ot = DAT_800779A4[0];
    prim->tpage.tag = ot[value] | (prim->tpage.tag & 0xFF000000);
    ot[value] = (u32)&prim->tpage & 0xFFFFFF;
}
