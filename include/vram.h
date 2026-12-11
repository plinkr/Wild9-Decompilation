// SPDX-License-Identifier: AGPL-3.0-or-later

// The vram module (src/game/vram.c): the allocator that places the VDAT
// images of W9.CDD in VRAM, right of the frame buffers.

#ifndef WILD9_VRAM_H
#define WILD9_VRAM_H

#include "types.h"
#include "psyq/libgpu.h"

#define VRAM_WIDTH 1024 // in 16 bit words
#define VRAM_HEIGHT 512

#define VRAM_AREA_COUNT 100

// VramArea.flags: KEEP survives VramReset (nothing in the game sets it),
// USED is an allocated area.
#define VRAM_AREA_KEEP 0x1
#define VRAM_AREA_USED 0x2

typedef struct {
    s32 flags; /* 0x00 */
    RECT rect; /* 0x04 */
} VramArea;

void VramClear(void);
void VramReset(s32 width);
s32 RectsOverlap(RECT* a, RECT* b);
s32 VramAlloc(RECT* rect, s32 slack);

#endif
