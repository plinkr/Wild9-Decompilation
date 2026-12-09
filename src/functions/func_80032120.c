// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "frame.h"
#include "heap.h"

void func_80032120(s32 x, s32 y, s32 w, s32 h, s32 flags) {
    func_80026B20_Sheet* sheet;
    func_80026B20_Frame* frames;
    POLY_FT4* prim;
    POLY_FT4* buf;
    func_80032120_Shade* shade;
    DR_TPAGE* mode;
    u32* ot;
    u32* ot2;
    s32 otz;
    s32 i;

    otz = 1;
    if (!(flags & 2)) {
        otz = 2;
    }
    sheet = D_8007C8C0[0x55].obj;
    if (sheet == NULL) {
        return;
    }
    frames = sheet->frames;
    if (sheet->unk4 < 9) {
        return;
    }
    buf = prim = HeapAlloc(
        ((((w + 7) >> 3) + ((h + 7) >> 3)) * 2 + 1) * sizeof(POLY_FT4) +
        sizeof(func_80032120_Shade));
    if (prim == NULL) {
        return;
    }
    HeapFreeDeferred(buf);
    prim->x0 = x;
    prim->y0 = y;
    prim++;
    func_80032018(buf, &frames[0], otz);
    prim->x0 = x + w;
    prim->y0 = y;
    func_80032018(prim++, &frames[2], otz);
    prim->x0 = x;
    prim->y0 = y + h;
    func_80032018(prim++, &frames[6], otz);
    prim->x0 = x + w;
    prim->y0 = y + h;
    func_80032018(prim++, &frames[8], otz);
    for (i = 8; i < w; i += 8) {
        prim->x0 = x + i;
        prim->y0 = y;
        func_80032018(prim++, &frames[1], otz);
        prim->x0 = x + i;
        prim->y0 = y + h;
        func_80032018(prim++, &frames[7], otz);
    }
    for (i = 8; i < h; i += 8) {
        prim->x0 = x;
        prim->y0 = y + i;
        func_80032018(prim++, &frames[3], otz);
        prim->x0 = x + w;
        prim->y0 = y + i;
        func_80032018(prim++, &frames[5], otz);
    }
    if (flags & 1) {
        sheet = D_8007C8C0[0x54].obj;
        if (sheet == NULL || sheet->unk4 <= 0) {
            return;
        }
        prim->x0 = x;
        prim->y0 = y + h + 1;
        func_80032018(prim++, &sheet->frames[0], otz);
    }
    frames = D_8007C8C0[0x55].obj->frames;
    // The buffer ends with the shade quad after the frame pieces.
    shade = (func_80032120_Shade*)prim;
    shade->poly.x0 = frames->x0 + x;
    shade->poly.y0 = frames->y0 + y;
    shade->poly.x1 = x + w - frames->x0;
    shade->poly.y1 = frames->y0 + y;
    shade->poly.x2 = frames->x0 + x;
    shade->poly.y2 = y + h - frames->y0;
    shade->poly.x3 = x + w - frames->x0;
    shade->poly.y3 = y + h - frames->y0;
    shade->poly.r0 = 0;
    shade->poly.g0 = 0;
    shade->poly.b0 = 0;
    shade->poly.code = 0x28;
    ot = g_CurOt;
    shade->poly.tag = ot[otz] | 0x05000000;
    ot[otz] = (u32)&shade->poly & 0xFFFFFF;
    mode = &shade->mode;
    setlen(mode, 1);
    mode->code[0] = 0xE1000640;
    ot2 = g_CurOt;
    mode->tag = ot2[otz] | (mode->tag & 0xFF000000);
    ot2[otz] = (u32)mode & 0xFFFFFF;
}
