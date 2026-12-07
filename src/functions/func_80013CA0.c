// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "prim.h"
#include "frame.h"

void func_80013CA0(D_8007B350_Slot* slot) {
    func_80026B20_Frame* rowFrames;
    s32 rows;
    s32 height;
    s32 scrollY;
    s32 dim;
    func_80026B20_Sheet* sheet;
    func_80026B20_Frame* frame;
    POLY_FT4* prim;
    s32 scrollX;
    s32 split;
    s32 rgbc;
    s32 rgbcDim;
    s32 value;
    s32 cols;
    s32 flag;
    s32 row;
    s32 col;
    s32 index;
    s32 phase;
    s32 wave;
    s32 slope;
    s32 offset;
    s32 x;

    scrollX = slot->unk14;
    scrollY = slot->unk18;
    split = slot->unkC;
    sheet = D_8007C8C0[slot->unk0].obj;
    dim = slot->unk10;
    if (sheet == NULL || sheet->unk10 == 0 || sheet->unk12 == 0) {
        SET_BG_COLOR();
        return;
    }
    g_CurDrawEnv->draw.isbg = 0;
    value = slot->unk24 + 0x80;
    rgbc = value | (value << 8) | (value << 16) | 0x2C000000;
    value >>= 1;
    rgbcDim = value | (value << 8) | (value << 16) | 0x2C000000;
    if (sheet->frames[0].flags & 0x10) {
        rgbc |= 0x02000000;
        rgbcDim |= 0x02000000;
    }
    cols = ((D_80081258.unk0 + 31) >> 5) + 3;
    rows = ((D_80081258.unk2 + 31) >> 5) + 1;
    if (sheet->unk10 + 1 < cols) {
        cols = sheet->unk10;
        scrollX--;
    }
    flag = 0;
    if (sheet->unk12 + 1 < rows) {
        flag = 1;
        rows = sheet->unk12;
        SET_BG_COLOR();
    }
    prim = func_8001E7BC(cols * 2 * rows * sizeof(POLY_FT4));
    if (prim == NULL) {
        SET_BG_COLOR();
        return;
    }
    func_8001EBF8(prim);
    phase = D_80077500;
    height = rows * 64;
    for (row = 0; row < rows; row++) {
        if (flag) {
            rowFrames = &sheet->frames[row * sheet->unk10];
        } else {
            index = row - 1 - (scrollY >> 5);
            if (index >= 0) {
                index %= sheet->unk12;
            } else {
                index = -index % sheet->unk12;
                if (index != 0) {
                    index = sheet->unk12 - index;
                }
            }
            rowFrames = &sheet->frames[index * sheet->unk10];
        }
        wave = D_8006FE08[phase] >> 25;
        phase = (phase + 0x400) & 0xFFF;
        slope = (D_8006FE08[phase] >> 25) - wave;
        for (col = 0; col < cols; col++) {
            index = col - 2 - (scrollX >> 5);
            x = (scrollX & 0x1F) + col * 32;
            if (index >= 0) {
                index %= sheet->unk10;
            } else {
                index = -index % sheet->unk10;
                if (index != 0) {
                    index = sheet->unk10 - index;
                }
            }
            frame = &rowFrames[index];
            if (split == -1 || row < split) {
                prim->x2 = prim->x0 = (scrollX & 0x1F) + col * 32 - 0x40;
                prim->x3 = prim->x1 = prim->x0 + 32;
            } else {
                offset = wave - 0x40;
                prim->x0 = x + offset;
                prim->x2 = prim->x0 + slope;
                prim->x1 = prim->x0 + 32;
                prim->x3 = prim->x2 + 32;
            }
            if (flag) {
                prim->y0 = scrollY + row * 32;
                prim->y1 = scrollY + row * 32;
            } else {
                prim->y0 = (scrollY & 0x1F) + row * 32 - 32;
                prim->y1 = (scrollY & 0x1F) + row * 32 - 32;
            }
            prim->y2 = prim->y3 = prim->y0 + 32;
            copyUV0Clut(prim, frame);
            copyUV1TPage(prim, frame);
            prim->v1 = frame->v0;
            prim->u2 = frame->u0;
            prim->v2 = frame->v1;
            copyUV3(prim, &frame->u1);
            if (dim == 0 || split == -1 || row < split) {
                setRGBC0(prim, rgbc);
            } else {
                setRGBC0(prim, rgbcDim);
            }
            // The ROM overwrites the dimmed colour with the full one.
            setRGBC0(prim, rgbc);
            addPrimLen(&g_CurOt[0x3FF], prim, 9);
            prim++;
            if (split == -1) {
                offset = wave - 0x20;
                prim->x0 = x + offset;
                prim->x2 = prim->x0 + slope;
                prim->x1 = prim->x0 + 32;
                prim->x3 = prim->x2 + 32;
                if (flag) {
                    prim->y0 = scrollY + height - row * 32;
                    prim->y1 = scrollY + height - row * 32;
                } else {
                    prim->y0 = (scrollY & 0x1F) + height - row * 32 + 32;
                    prim->y1 = (scrollY & 0x1F) + height - row * 32 + 32;
                }
                prim->y2 = prim->y3 = prim->y0 - 32;
                copyUV0Clut(prim, frame);
                copyUV1TPage(prim, frame);
                prim->v1 = frame->v0;
                prim->u2 = frame->u0;
                prim->v2 = frame->v1;
                copyUV3(prim, &frame->u1);
                if (dim == 0) {
                    setRGBC0(prim, rgbc);
                } else {
                    setRGBC0(prim, rgbcDim);
                }
                addPrimLen(&g_CurOt[0x3FF], prim, 9);
                prim++;
            }
        }
    }
    D_80077500 = (D_80077500 + 0x40) & 0xFFF;
}
