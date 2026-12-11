// SPDX-License-Identifier: AGPL-3.0-or-later
// The vram module (VramClear to VramAlloc): the allocator that places each
// VDAT image of W9.CDD in VRAM, right of the frame buffers. ScreenInit resets
// it for each level and the VDAT case of CddChunkHandle asks it for room.

#include "types.h"
#include "decomp.h"
#include "vram.h"

// The first column an image may take: the screen width, rounded up to 16.
static s32 s_VramStartX = 0;

// A tentative definition: a common in the ROM.
VramArea g_VramAreas[VRAM_AREA_COUNT];

void VramClear(void) {
    s32 i;

    for (i = VRAM_AREA_COUNT - 1; i >= 0; i--) {
        g_VramAreas[i].flags = 0;
    }
}

// Frees every area but the kept ones; images go right of `width` columns.
void VramReset(s32 width) {
    s32 i;

    for (i = 0; i < VRAM_AREA_COUNT; i++) {
        if (!(g_VramAreas[i].flags & VRAM_AREA_KEEP)) {
            g_VramAreas[i].flags = 0;
        }
    }
    s_VramStartX = (width + 15) & ~15;
}

s32 RectsOverlap(RECT* a, RECT* b) {
    if (b->x >= a->x + a->w || b->y >= a->y + a->h) {
        return 0;
    }
    if (a->x >= b->x + b->w) {
        return 0;
    }
    return a->y < b->y + b->h;
}

// Finds room for rect: takes a free area and scans the rows from the top and
// the columns from s_VramStartX. Past each used area it overlaps it tries the
// next multiple of 16 words, or the next 64 word texture page column when
// that would lie more than `slack` words into its column. Returns the
// position as `(y << 16) | x`, or `-1`.
s32 VramAlloc(RECT* rect, s32 slack) {
    VramArea* area;
    s32 i;
    s16 right;

    if (rect->w == 0) {
        return -1;
    }
    if (rect->h == 0) {
        return -1;
    }
    area = NULL;
    for (i = 0; i < VRAM_AREA_COUNT; i++) {
        if (!(g_VramAreas[i].flags & VRAM_AREA_USED)) {
            area = &g_VramAreas[i];
            area->rect = *rect;
            break;
        }
    }
    if (area == NULL) {
        return -1;
    }
    for (area->rect.y = 0; area->rect.y <= VRAM_HEIGHT - area->rect.h;
         area->rect.y++) {
        for (area->rect.x = s_VramStartX;
             area->rect.x <= VRAM_WIDTH - area->rect.w;) {
            for (i = 0; i < VRAM_AREA_COUNT; i++) {
                if ((g_VramAreas[i].flags & VRAM_AREA_USED) &&
                    RectsOverlap(&area->rect, &g_VramAreas[i].rect)) {
                    break;
                }
            }
            if (i >= VRAM_AREA_COUNT) {
                area->flags |= VRAM_AREA_USED;
                return area->rect.x | (area->rect.y << 16);
            }
            right = g_VramAreas[i].rect.x + g_VramAreas[i].rect.w + 15;
            area->rect.x = right & ~15;
            if (slack < (right & 0x30)) {
                area->rect.x = ((right & ~15) + 0x3F) & ~0x3F;
            }
        }
        // A texture page is 256 lines high: when the next row would put the
        // image across line 256, go on from line 256.
        if ((area->rect.y < 0x100) && (area->rect.y + area->rect.h >= 0x100)) {
            area->rect.y = 0xFF;
        }
    }
    return -1;
}
