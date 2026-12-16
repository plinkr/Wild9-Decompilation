// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "prim.h"
#include "frame.h"
#include "heap.h"
#include "sprite_table.h"

// The angle in two parts: as one expression GCC moves the vertex offsets out
// of the shifted part, which the ROM adds first.
static inline s32 func_80051A28_wave(s32 a, s32 b) {
    return D_8006FE08_HI((a + b) & 0xFFF) >> 9;
}

// Draws frame 0 of sheet 42 as a grid of `size[0]` by `size[1]` points from
// `pos`, 16 pixels apart, each point moved by the angle table at `angle`.
void func_80051A28(s32* angle, s32* pos, s32* size) {
    u16 uv0[2];
    u16 uv[2];
    u16 duv[2];
    s32 phase0[2];
    s32 phase[2];
    POLY_FT4* prim;
    SpriteFrame* frame;
    u16 clut;
    u16 tpage;
    s32 x;
    s32 i;
    s32 j;
    u32* ot;

    if (g_SpriteTable[42].sheet == NULL) {
        return;
    }
    prim = HeapAllocTop(sizeof(POLY_FT4) * size[0] * size[1]);
    if (prim == NULL) {
        return;
    }
    HeapFreeDeferred(prim);
    frame = &g_SpriteTable[42].sheet->frames[0];
    tpage = frame->tpage;
    clut = frame->clut;
    phase0[0] = angle[0];
    phase0[1] = angle[1];
    uv0[0] = frame->u0 << 8;
    uv0[1] = frame->v0 << 8;
    duv[0] = ((frame->u1 << 8) - uv0[0]) / (size[0] - 1);
    duv[1] = ((frame->v1 << 8) - uv0[1]) / (size[1] - 1);
    phase[1] = phase0[1];
    for (j = size[1] - 1, uv[1] = uv0[1]; j > 0; j--) {
        x = pos[0];
        phase[0] = phase0[0];
        for (i = size[0] - 1, uv[0] = uv0[0]; i > 0; i--) {
            prim->x0 = pos[0] + func_80051A28_wave(phase[0], phase[1] >> 2);
            prim->y0 = pos[1] + func_80051A28_wave(phase[1], phase[0] >> 1);
            prim->x1 = pos[0] + 0x10 +
                       func_80051A28_wave(phase[0], (phase[1] >> 2) + 0x64);
            prim->y1 =
                pos[1] + func_80051A28_wave(phase[1], (phase[0] + 0x64) >> 1);
            prim->x2 =
                pos[0] + func_80051A28_wave(phase[0], (phase[1] + 0x50) >> 2);
            prim->y2 = pos[1] + 0x10 +
                       func_80051A28_wave(phase[1], (phase[0] >> 1) + 0x50);
            prim->x3 =
                pos[0] + 0x10 +
                func_80051A28_wave(phase[0], ((phase[1] + 0x50) >> 2) + 0x64);
            prim->y3 =
                pos[1] + 0x10 +
                func_80051A28_wave(phase[1], ((phase[0] + 0x64) >> 1) + 0x50);
            setRGBC0(prim, 0x404040);
            prim->u0 = uv[0] >> 8;
            prim->v0 = uv[1] >> 8;
            prim->u1 = (uv[0] + duv[0]) >> 8;
            prim->v1 = uv[1] >> 8;
            prim->u2 = uv[0] >> 8;
            prim->v2 = (uv[1] + duv[1]) >> 8;
            prim->u3 = (uv[0] + duv[0]) >> 8;
            prim->v3 = (uv[1] + duv[1]) >> 8;
            prim->tpage = tpage;
            prim->clut = clut;
            prim->code = 0x2E;
            ot = g_CurOt;
            prim->tag = ot[10] | 0x09000000;
            ot[10] = (u32)prim & 0xFFFFFF;
            prim++;
            pos[0] += 0x10;
            phase[0] += 0x64;
            uv[0] += duv[0];
        }
        pos[0] = x;
        pos[1] += 0x10;
        phase[1] += 0x50;
        uv[1] += duv[1];
    }
}
