// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "frame.h"
#include "sprite_table.h"

// Draws digits[1] and digits[2] (func_800538C8) right to left from (x, y)
// with frame 15 of sheet 115, 23 pixels each; returns the bytes used below
// `buf`.
s32 func_80053F80(s32 x, s32 y, s32* digits, void* buf) {
    SpriteFrame* frame;
    func_800524A4_Quad* prim;
    s16 u[4];
    s16 v[2];
    u32* ot;
    s32 i;

    if (g_SpriteTable[115].sheet == NULL) {
        return 0;
    }
    if (g_SpriteTable[115].sheet->frameCount < 15) {
        return 0;
    }
    frame = &g_SpriteTable[115].sheet->frames[15];
    prim = buf;
    for (i = 0; i < 2; i++) {
        prim->tpage = frame->tpage;
        prim->clut = frame->clut;
        u[0] = frame->u0;
        u[1] = frame->u1;
        v[0] = frame->v0 + digits[i + 1] * 23 / 256;
        v[1] = frame->v0 + digits[i + 1] * 23 / 256 + 23;
        prim->uv0 = u[0] | (v[0] << 8);
        prim->uv2 = u[0] | (v[1] << 8);
        prim->uv1 = u[1] | (v[0] << 8);
        prim->uv3 = u[1] | (v[1] << 8);
        prim->xy0 = x | (y << 16);
        prim->xy2 = x | ((y + 23) << 16);
        prim->xy1 = (x + 23) | (y << 16);
        prim->xy3 = (x + 23) | ((y + 23) << 16);
        if (frame->flags & SPRITE_FRAME_SEMI_TRANS) {
            prim->rgbc.c.code = 0x3F;
        } else {
            prim->rgbc.c.code = 0x3D;
        }
        ot = g_CurOt;
        prim->tag = ot[2] | 0x0C000000;
        ot[2] = (u32)prim & 0xFFFFFF;
        x -= 23;
        prim--;
    }
    return sizeof(func_800524A4_Quad) * 2;
}
