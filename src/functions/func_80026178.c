// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"

// Moves every frame of `sheet` to where the sheet was loaded in VRAM
// (`unk8`): shifts the u/v coordinates (u by the x offset within the texture
// page, scaled to the frame's colour depth), then rebuilds `tpage` and
// `clut` from the frame's page and CLUT positions plus the sheet's.
void func_80026178(func_80026B20_Sheet* sheet) {
    s32 i;
    s32 value;
    s32 mode;
    s32 x;
    s32 y;

    for (i = 0; i < sheet->unk4; i++) {
        // !FAKE: `x` also holds the x offset within the texture page; an
        // `offset` local of its own takes $a0 instead of the ROM's $a1.
        x = sheet->unk8.x & 0x3F;
        if (x != 0) {
            mode = sheet->frames[i].flags & 3;
            switch (mode) {
            case 1:
                x <<= 1;
                break;
            case 0:
                x <<= 2;
                break;
            }
            value = sheet->frames[i].u0 + x;
            if (value >= 0x100) {
                value = 0xFF;
            }
            sheet->frames[i].u0 = value;
            value = sheet->frames[i].u1 + x;
            if (value >= 0x100) {
                value = 0xFF;
            }
            sheet->frames[i].u1 = value;
        }
        value = sheet->frames[i].v0 + (sheet->unk8.y & 0xFF);
        if (value >= 0x100) {
            value = 0xFF;
        }
        sheet->frames[i].v0 = value;
        value = sheet->frames[i].v1 + (sheet->unk8.y & 0xFF);
        if (value >= 0x100) {
            value = 0xFF;
        }
        sheet->frames[i].v1 = value;
        x = sheet->frames[i].unk14 + sheet->unk8.x;
        y = sheet->frames[i].unk16 + sheet->unk8.y;
        sheet->frames[i].tpage =
            getTPage(sheet->frames[i].flags & 3,
                     (sheet->frames[i].flags & 0xC) >> 2, x, y);
        x = sheet->frames[i].unk18 + sheet->unk8.x;
        y = sheet->frames[i].unk1A + sheet->unk8.y;
        sheet->frames[i].clut = getClut(x, y);
    }
}
