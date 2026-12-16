// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "prim.h"
#include "frame.h"
#include "sprite_table.h"

// Adds frame `index` of sheet `slot` at (x, y) in front of `buf`; returns
// the new start of the buffer.
void* func_80054978(s32 x, s32 y, s32 slot, s32 index, void* buf) {
    func_80054978_Sprite* prim = buf;
    SpriteSheet* sheet;
    SpriteFrame* frame;
    u32* ot;

    sheet = g_SpriteTable[slot].sheet;
    if (sheet == NULL) {
        return prim;
    }
    if (index >= sheet->frameCount) {
        return prim;
    }
    frame = &sheet->frames[index];
    prim--;
    prim->sprt.x0 = frame->x0 + x;
    prim->sprt.y0 = frame->y0 + y;
    prim->sprt.w = frame->x1 - frame->x0;
    prim->sprt.h = frame->y1 - frame->y0;
    copyUV0Clut(&prim->sprt, frame);
    if (frame->flags & SPRITE_FRAME_SEMI_TRANS) {
        setRGBC0(&prim->sprt, 0x67808080);
    } else {
        setRGBC0(&prim->sprt, 0x65808080);
    }
    addPrimLen(g_CurOt + 1, &prim->sprt, 4);
    setlen(&prim->tpage, 1);
    // The ROM reads the OT between the two DR_TPAGE stores.
    ot = g_CurOt;
    prim->tpage.code[0] = _get_mode(1, 1, frame->tpage);
    prim->tpage.tag = ot[1] | (prim->tpage.tag & 0xFF000000);
    ot[1] = (u32)&prim->tpage & 0xFFFFFF;
    return prim;
}
