// SPDX-License-Identifier: AGPL-3.0-or-later

// Helper shared by the movie player functions (D_80077AA0). src/main.c
// includes every function in one unit, so it lives here, not in a .c.

#ifndef WILD9_MOVIE_H
#define WILD9_MOVIE_H

#include "functions.h"
#include "globals.h"

// Starts decoding the current slice into the active image buffer.
static inline void func_80056740_SliceOut(void) {
    // Unused, but GCC 2.8.1 keeps an inlined function's frame: both callers
    // have these 8 bytes (any 5 to 8 byte aggregate matches).
    RECT rect;

    DecDCTout(D_80077AA0->imgbuf[D_80077AA0->imgid],
              (D_80077AA0->slice.w * ((D_80077AA0->slice.h + 15) & ~15)) >> 1);
}

#endif
