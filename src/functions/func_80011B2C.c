// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "prim.h"
#include "frame.h"

void func_80011B2C(void) {
    RECT vram;
    POLY_FT4* prim;
    s32 x;
    s32 remaining;
    s32 dx;
    s32 dy;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y2;
    s32 w;
    s32 h;
    s32 step;
    // s16: its extension to the s32 argument is what loop.c moves out of the
    // loop first, which keeps the address of D_80069D88 inside it.
    s16 height;
    s32 vramY;

    func_80039D4C();
    if (!(g_DrawBufferIndex & 1)) {
        prim = D_80077C10;
        vram.y = 0x100;
        vram.x = 0;
    } else {
        prim = D_80077D50;
        vram.y = 0;
        vram.x = 0;
    }
    remaining = D_80081258.unk0;
    dx = (D_80081258.unk0 - func_80024300(D_80077464, remaining, 8)) >> 1;
    x = 0;
    dy = (D_80081258.unk2 - func_80024300(D_80077464, D_80081258.unk2, 8)) >> 1;
    dx += D_80077468;
    dy += D_8007746C;
    step = 0xC0;
    height = 0xF0;
    while (remaining > 0) {
        x0 = func_80024300(D_80077464, x, 8);
        y0 = func_80024300(D_80077464, 0, 8);
        // Both arms scale the height: the ROM has the call in each.
        if (remaining >= step) {
            x1 = func_80024300(D_80077464, x + step, 8);
            y2 = func_80024300(D_80077464, height, 8);
            w = step;
            h = height;
        } else {
            x1 = func_80024300(D_80077464, x + remaining, 8);
            y2 = func_80024300(D_80077464, height, 8);
            w = remaining;
            h = height;
        }
        x0 += dx;
        y0 += dy;
        x1 += dx;
        y2 += dy;
        prim->v2 = h;
        prim->v3 = h;
        prim->x0 = x0;
        prim->y0 = y0;
        prim->x1 = x1;
        prim->y1 = y0;
        prim->x2 = x0;
        prim->y2 = y2;
        prim->x3 = x1;
        prim->y3 = y2;
        prim->u0 = 0;
        prim->v0 = 0;
        prim->u1 = w;
        prim->v1 = 0;
        prim->u2 = 0;
        prim->u3 = w;
        prim->r0 = D_80069D88[0];
        prim->g0 = D_80069D88[1];
        prim->b0 = D_80069D88[2];
        vramY = vram.y;
        prim->tpage = ((vram.x + x) >> 6) | ((vramY & 0x100) >> 4) | 0x100;
        if (D_80077A74 == -1) {
            prim->code = 0x2C;
            addPrimLen(&g_CurOt[0x3FF], prim, 9);
        } else {
            prim->code = 0x2E;
            prim->tpage |= D_80077A74 << 5;
            addPrimLen(g_CurOt, prim, 9);
        }
        x += step;
        remaining -= step;
        prim++;
    }
}
