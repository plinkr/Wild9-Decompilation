// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Finds room in VRAM for rect: takes a free slot of D_8007C2D8 and scans
// rows from the top and columns from D_80077584, skipping past each used
// area it overlaps. Returns the position as (y << 16) | x, or -1.
s32 func_800211E0(RECT* rect, s32 arg1) {
    D_8007C2D8_Entry* slot;
    s32 i;
    s16 x;

    if (rect->w == 0) {
        return -1;
    }
    if (rect->h == 0) {
        return -1;
    }
    slot = NULL;
    for (i = 0; i < 100; i++) {
        if (!(D_8007C2D8[i].flags & 2)) {
            slot = &D_8007C2D8[i];
            slot->unk4 = *rect;
            break;
        }
    }
    if (slot == NULL) {
        return -1;
    }
    for (slot->unk4.y = 0; slot->unk4.y <= 0x200 - slot->unk4.h;
         slot->unk4.y++) {
        for (slot->unk4.x = D_80077584; slot->unk4.x <= 0x400 - slot->unk4.w;) {
            for (i = 0; i < 100; i++) {
                if ((D_8007C2D8[i].flags & 2) &&
                    func_8002116C(&slot->unk4, &D_8007C2D8[i].unk4)) {
                    break;
                }
            }
            if (i >= 100) {
                slot->flags |= 2;
                return slot->unk4.x | (slot->unk4.y << 16);
            }
            x = D_8007C2D8[i].unk4.x + D_8007C2D8[i].unk4.w + 15;
            slot->unk4.x = x & ~15;
            if (arg1 < (x & 0x30)) {
                slot->unk4.x = ((x & ~15) + 0x3F) & ~0x3F;
            }
        }
        if (slot->unk4.y < 0x100 && slot->unk4.y + slot->unk4.h >= 0x100) {
            slot->unk4.y = 0xFF;
        }
    }
    return -1;
}
