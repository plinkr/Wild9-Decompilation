// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSPU S_RMP0.OBJ: where the reverb work area of each mode starts, with no
// code in the game. The object's name is PsyQ 4.3's, which has each table of
// s_rmp.c in an object of its own; the other two are not in the game.
// Ported from psy-q-decomp src/spu/s_rmp.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "globals.h"

s32 _spu_rev_startaddr[10] = {
    0xFFFE, 0xFB28, 0xFC18, 0xF6F8, 0xF204,
    0xEA44, 0xE128, 0xCFF8, 0xCFF8, 0xF880,
};
