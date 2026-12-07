// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "prim.h"
#include "frame.h"

// Sine of the phase (high half of a D_8006FE08 entry) as an x or y offset.
#define WAVE_X(phase) (D_8006FE08[(phase) & 0xFFF] >> 24)
#define WAVE_Y(phase) (D_8006FE08[(phase) & 0xFFF] >> 25)

void func_800148CC(D_8007B350_Slot* slot) {
    func_80026B20_Sheet* sheet;
    func_80026B20_Frame* rowFrames;
    func_80026B20_Frame* frame;
    POLY_FT4* prim;
    s32 rgbc;
    s32 value;
    s32 cols;
    s32 rows;
    s32 row;
    s32 col;
    s32 x;
    s32 y;
    s32 px;
    s32 py;
    s32 xp;

    sheet = D_8007C8C0[slot->unk0].obj;
    if (sheet == NULL || sheet->unk10 == 0 || sheet->unk12 == 0) {
        SET_BG_COLOR();
        return;
    }
    SET_BG_COLOR();
    value = slot->unk24 + 0x80;
    rgbc = value | (value << 8) | (value << 16) | 0x2C000000;
    if (sheet->frames[0].flags & 0x10) {
        rgbc |= 0x02000000;
    }
    cols = ((D_80081258.unk0 + 31) >> 5) + 1;
    rows = ((D_80081258.unk2 + 31) >> 5) + 1;
    prim = func_8001E7BC(cols * rows * sizeof(POLY_FT4));
    if (prim == NULL) {
        SET_BG_COLOR();
        return;
    }
    func_8001EBF8(prim);
    D_800776E0 += 0x20;
    D_800776E4 += 0x40;
    py = 0;
    for (row = 0; row < rows; row++) {
        py += 0x40;
        px = 0;
        rowFrames = &sheet->frames[(row & 7) << 4];
        for (col = 0; col < cols; col++) {
            px += 0x80;
            x = col * 32;
            xp = px + D_800776E0;
            prim->x0 = x + WAVE_X(xp + py * 2);
            prim->x2 = x + WAVE_X(xp + (py + 0x40) * 2);
            prim->x1 = x + 32 + WAVE_X(xp + 0x80 + py * 2);
            prim->x3 = x + 32 + WAVE_X(xp + 0x80 + (py + 0x40) * 2);
            y = row * 32;
            prim->y0 = y + WAVE_Y(px * 2 + py + D_800776E4);
            prim->y1 = y + WAVE_Y((px + 0x80) * 2 + py + D_800776E4);
            prim->y2 = y + 32 + WAVE_Y(px * 2 + py + D_800776E4 + 0x40);
            prim->y3 =
                y + 32 + WAVE_Y((px + 0x80) * 2 + py + D_800776E4 + 0x40);
            frame = &rowFrames[col & 0xF];
            copyUV0Clut(prim, frame);
            copyUV1TPage(prim, frame);
            prim->v1 = frame->v0;
            prim->u2 = frame->u0;
            prim->v2 = frame->v1;
            copyUV3(prim, &frame->u1);
            setRGBC0(prim, rgbc);
            addPrimLen(&g_CurOt[0x3FF], prim, 9);
            prim++;
        }
    }
}
