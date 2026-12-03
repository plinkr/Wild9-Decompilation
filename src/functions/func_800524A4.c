// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Draws frame 3 of sheet 102 as a 22x16 quad at (x, y), its texture
// scrolled down by `scroll >> 8`; lighter on top than at the bottom.
void func_800524A4(s32 x, s32 y, s32 scroll, void* buf) {
    func_800524A4_Quad* prim = buf;
    func_80026B20_Sheet* sheet;
    func_80026B20_Frame* frame;
    s16 u[4];
    s16 v[2];
    u32* ot;

    sheet = D_8007C8C0[102].obj;
    if (sheet == NULL || sheet->unk4 < 4) {
        return;
    }
    frame = &sheet->frames[3];
    prim->tpage = frame->tpage;
    prim->clut = frame->clut;
    prim->rgbc.word = 0x808080;
    prim->rgb1 = 0x808080;
    prim->rgb2 = 0x606060;
    prim->rgb3 = 0x606060;
    u[0] = frame->u0;
    u[1] = frame->u1;
    v[0] = frame->v0 + (scroll >> 8);
    v[1] = frame->v0 + (scroll >> 8) + 16;
    prim->uv0 = u[0] | (v[0] << 8);
    prim->uv2 = u[0] | (v[1] << 8);
    prim->uv1 = u[1] | (v[0] << 8);
    prim->uv3 = u[1] | (v[1] << 8);
    prim->xy0 = x | (y << 16);
    prim->xy2 = x | ((y + 16) << 16);
    prim->xy1 = (x + 22) | (y << 16);
    prim->xy3 = (x + 22) | ((y + 16) << 16);
    if (frame->flags & 0x10) {
        prim->rgbc.c.code = 0x3E;
    } else {
        prim->rgbc.c.code = 0x3C;
    }
    ot = D_800779A4[0];
    prim->tag = ot[2] | 0x0C000000;
    ot[2] = (u32)prim & 0xFFFFFF;
}
