// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "prim.h"

void func_80013774(D_8007B350_Slot* slot) {
    func_80026B20_Sheet* sheet;
    func_80026B20_Frame* rowFrames;
    func_80026B20_Frame* frame;
    func_800150B0_Prim* prim;
    s32 scrollX;
    s32 scrollY;
    s32 rgbc;
    s32 value;
    s32 cols;
    s32 rows;
    s32 flag;
    s32 row;
    s32 col;
    s32 index;
    u32* ot;
    u32* ot2;
    u32** table;

    scrollX = slot->unk14;
    scrollY = slot->unk18;
    sheet = D_8007C8C0[slot->unk0].obj;
    if (sheet == NULL || sheet->unk10 == 0 || sheet->unk12 == 0) {
        SET_BG_COLOR();
        return;
    }
    D_80077948->draw.isbg = 0;
    value = slot->unk24 + 0x80;
    rgbc = value | (value << 8) | (value << 16) | 0x64000000;
    if (sheet->frames[0].flags & 0x10) {
        rgbc |= 0x02000000;
    }
    cols = ((D_80081258.unk0 + 31) >> 5) + 1;
    if (sheet->unk10 + 1 < cols) {
        cols = sheet->unk10;
        scrollX--;
    }
    flag = 0;
    if (slot->unk8 & 0x40) {
        if (scrollY > 0) {
            flag = 1;
            rows = ((D_80081258.unk2 - scrollY + 31) >> 5) + 1;
        } else if ((sheet->unk12 << 5) + scrollY >= D_80081258.unk2) {
            rows = ((D_80081258.unk2 + 31) >> 5) + 1;
        } else {
            rows = sheet->unk12 + (scrollY >> 5);
        }
        SET_BG_COLOR();
    } else {
        rows = ((D_80081258.unk2 + 31) >> 5) + 1;
    }
    if (sheet->unk12 + 1 < rows) {
        flag = 1;
        rows = sheet->unk12;
        SET_BG_COLOR();
    }
    prim = func_8001E7BC(cols * rows * sizeof(func_800150B0_Prim));
    if (prim == NULL) {
        SET_BG_COLOR();
        return;
    }
    func_8001EBF8(prim);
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
        for (col = 0; col < cols; col++) {
            index = col - 1 - (scrollX >> 5);
            if (index >= 0) {
                index %= sheet->unk10;
            } else {
                index = -index % sheet->unk10;
                if (index != 0) {
                    index = sheet->unk10 - index;
                }
            }
            prim->sprt.x0 = (scrollX & 0x1F) + col * 32 - 32;
            frame = &rowFrames[index];
            if (flag) {
                prim->sprt.y0 = scrollY + row * 32;
            } else {
                prim->sprt.y0 = (scrollY & 0x1F) + row * 32 - 32;
            }
            prim->sprt.w = 32;
            prim->sprt.h = 32;
            copyUV0Clut(&prim->sprt, frame);
            setRGBC0(&prim->sprt, rgbc);
            ot = D_800779A4[0];
            prim->sprt.tag = ot[0x3FF] | 0x04000000;
            ot[0x3FF] = (u32)&prim->sprt & 0xFFFFFF;
            // !FAKE: reading the OT table through a local lets its load move
            // above the tpage stores as in the ROM; the module likely declared
            // D_800779A4 as a scalar (func_800150B0, func_8001F2D0).
            table = D_800779A4;
            setDrawTPage(&prim->tpage, 1, 1, frame->tpage);
            ot2 = table[0];
            prim->tpage.tag = ot2[0x3FF] | (prim->tpage.tag & 0xFF000000);
            ot2[0x3FF] = (u32)&prim->tpage & 0xFFFFFF;
            prim++;
        }
    }
}
