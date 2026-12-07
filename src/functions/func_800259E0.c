// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "prim.h"
#include "frame.h"

// Adds character `c` of the sheet in slot `index` at (x, y) as the next
// POLY_GT4 of D_80077940 and returns its advance (as func_800258EC counts it).
s32 func_800259E0(u8 c, s32 x, s32 y, D_8006E448_Entry* colors, s32 index) {
    func_80026B20_Sheet* sheet;
    func_80026B20_Frame* frame;

    if (D_80077B54 >= D_80077B48) {
        return 0;
    }
    sheet = D_8007C8C0[index].obj;
    if (sheet == NULL) {
        return 8;
    }
    c = func_800257B0(c);
    if (c != 0 && c < sheet->unk4) {
        frame = &sheet->frames[c];
        copyUV0Clut(D_80077940, frame);
        copyUV1TPage(D_80077940, frame);
        D_80077940->v1 = frame->v0;
        D_80077940->u2 = frame->u0;
        D_80077940->v2 = frame->v1;
        copyUV3(D_80077940, &frame->u1);
        setRGBC0(D_80077940, colors->rgb[0]);
        setRGBP1(D_80077940, colors->rgb[1]);
        setRGBP2(D_80077940, colors->rgb[2]);
        setRGBP3(D_80077940, colors->rgb[3]);
        setcode(D_80077940, 0x3C);
        if (colors == &D_8006E448[8]) {
            addPrimLen(&g_CurOt[0], D_80077940, 12);
        } else {
            addPrimLen(&g_CurOt[1], D_80077940, 12);
        }
        if (!(sheet->unk12 & 1)) {
            D_80077940->x0 = frame->x0 + x;
            D_80077940->y0 = frame->y0 + y;
            D_80077940->x1 = frame->x1 + x;
            D_80077940->y1 = frame->y0 + y;
            D_80077940->x2 = frame->x0 + x;
            D_80077940->y2 = frame->y1 + y;
            D_80077940->x3 = frame->x1 + x;
            D_80077940->y3 = frame->y1 + y;
        } else {
            D_80077940->x0 = x;
            D_80077940->y0 = frame->y0 + y;
            D_80077940->x1 = frame->x1 + x - frame->x0;
            D_80077940->y1 = frame->y0 + y;
            D_80077940->x2 = x;
            D_80077940->y2 = frame->y1 + y + 1;
            D_80077940->x3 = frame->x1 + x - frame->x0;
            D_80077940->y3 = frame->y1 + y + 1;
        }
        D_80077940++;
        D_80077B54++;
        if (sheet->unk12 & 1) {
            return frame->u1 - frame->u0 + 1;
        }
    }
    if (sheet->unk10 != 0) {
        return sheet->unk10;
    }
    return 8;
}
