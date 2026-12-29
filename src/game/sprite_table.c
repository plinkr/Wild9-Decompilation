// SPDX-License-Identifier: AGPL-3.0-or-later
// The sprite table module (SpriteTableClear to SpriteTableTickFrames): see
// sprite_table.h.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "sprite_table.h"

SpriteTableEntry g_SpriteTable[SPRITE_TABLE_SIZE];

void SpriteTableClear(void) {
    s32 i;

    for (i = SPRITE_TABLE_SIZE - 1; i >= 0; i--) {
        g_SpriteTable[i].sheet = NULL;
    }
}

// u and v move by the image's offset within its texture page; u in texels,
// of which a VRAM word holds four at 4 bits and two at 8.
void SpriteSheetRelocate(SpriteSheet* sheet) {
    s32 i;
    s32 value;
    s32 mode;
    s32 x;
    s32 y;

    for (i = 0; i < sheet->frameCount; i++) {
        // `x` also holds the offset within the texture page: a local of its
        // own takes $a0, and the ROM keeps the offset in $a1, the register
        // of the page and CLUT x below.
        x = sheet->vram.x & 0x3F;
        if (x != 0) {
            mode = sheet->frames[i].flags & 3;
            switch (mode) {
            case TEXTURE_8BIT:
                x <<= 1;
                break;
            case TEXTURE_4BIT:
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
        value = sheet->frames[i].v0 + (sheet->vram.y & 0xFF);
        if (value >= 0x100) {
            value = 0xFF;
        }
        sheet->frames[i].v0 = value;
        value = sheet->frames[i].v1 + (sheet->vram.y & 0xFF);
        if (value >= 0x100) {
            value = 0xFF;
        }
        sheet->frames[i].v1 = value;
        x = sheet->frames[i].tpageX + sheet->vram.x;
        y = sheet->frames[i].tpageY + sheet->vram.y;
        sheet->frames[i].tpage =
            getTPage(sheet->frames[i].flags & 3,
                     (sheet->frames[i].flags & 0xC) >> 2, x, y);
        x = sheet->frames[i].clutX + sheet->vram.x;
        y = sheet->frames[i].clutY + sheet->vram.y;
        sheet->frames[i].clut = getClut(x, y);
    }
}

void SpriteTableRegister(SpriteSheet* sheet) {
    if (sheet->id < SPRITE_TABLE_SIZE) {
        g_SpriteTable[sheet->id].sheet = sheet;
        g_SpriteTable[sheet->id].frame = 0;
    }
}

// Both level loaders call it right after SpriteTableClear.
void func_80026338(void) {}

void SpriteTableTickFrames(void) {
    s32 i;

    for (i = 0; i < SPRITE_TABLE_SIZE; i++) {
        SpriteTableEntry* entry = &g_SpriteTable[i];

        if ((entry->sheet != NULL) &&
            (++entry->frame >= entry->sheet->frameCount)) {
            entry->frame = 0;
        }
    }
}
