// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "frame.h"
#include "sprite_table.h"

// Draws digits[1] and digits[2] (func_800538C8) right to left from (x, y)
// with frame 0 of sheet 155, the digit value scrolling the texture; returns
// the bytes used below `buf`.
s32 func_8005231C(s32 x, s32 y, s32* digits, void* buf) {
    SpriteFrame* frame;
    func_800524A4_Quad* prim;
    s16 u[4];
    s16 v[2];
    u32* ot;
    s32 i;

    if (g_SpriteTable[155].sheet == NULL) {
        return 0;
    }
    frame = g_SpriteTable[155].sheet->frames;
    prim = buf;
    for (i = 0; i < 2; i++) {
        prim->tpage = frame->tpage;
        prim->clut = frame->clut;
        prim->rgbc.word = 0xA0A0A0;
        prim->rgb1 = 0xA0A0A0;
        prim->rgb2 = 0x303030;
        prim->rgb3 = 0x303030;
        u[0] = frame->u0;
        u[1] = frame->u1;
        v[0] = frame->v0 + (digits[i + 1] >> 5);
        v[1] = frame->v0 + (digits[i + 1] >> 5) + 8;
        prim->uv0 = u[0] | (v[0] << 8);
        prim->uv2 = u[0] | (v[1] << 8);
        prim->uv1 = u[1] | (v[0] << 8);
        prim->uv3 = u[1] | (v[1] << 8);
        prim->xy0 = x | (y << 16);
        prim->xy2 = x | ((y + 8) << 16);
        prim->xy1 = (x + 6) | (y << 16);
        prim->xy3 = (x + 6) | ((y + 8) << 16);
        if (frame->flags & SPRITE_FRAME_SEMI_TRANS) {
            prim->rgbc.c.code = 0x3E;
        } else {
            prim->rgbc.c.code = 0x3C;
        }
        ot = g_CurOt;
        prim->tag = ot[2] | 0x0C000000;
        ot[2] = (u32)prim & 0xFFFFFF;
        x -= 7;
        prim--;
    }
    return sizeof(func_800524A4_Quad) * 2;
}
