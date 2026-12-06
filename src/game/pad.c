// SPDX-License-Identifier: AGPL-3.0-or-later
// The pad module (func_8001D878 to func_8001DF7C) as one translation unit
// (UNITS in the Makefile), with the data it defines: the .data and .sdata
// below, the .sbss tables of pad_tables.h and its commons.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "pad_tables.h" // IWYU pragma: keep

// Button maps from the raw pad bits to the game's (func_8001DB68): the
// default one and the two that D_8007B350.vars.unk28 selects for pad 0.
u16 D_8006A3E4[16] = {
    0x1000, 0x4000, 0x8000, 0x2000, 0x0010, 0x0080, 0x0020, 0x0040,
    0x0004, 0x0001, 0x0008, 0x0002, 0x0800, 0x0100, 0x0200, 0x0400,
};
u16 D_8006A404[16] = {
    0x1000, 0x4000, 0x8000, 0x2000, 0x0008, 0x0004, 0x0020, 0x0010,
    0x0080, 0x0001, 0x0040, 0x0002, 0x0800, 0x0100, 0x0200, 0x0400,
};
u16 D_8006A424[16] = {
    0x1000, 0x4000, 0x8000, 0x2000, 0x0020, 0x0010, 0x0040, 0x0080,
    0x0004, 0x0001, 0x0008, 0x0002, 0x0800, 0x0100, 0x0200, 0x0400,
};

// The actuator alignment func_8001DF7C passes to PadSetActAlign, and the mode
// word (5 records pad 0, 6 replays it), which other modules reach through
// lui/%lo, not $gp.
u8 g_PadActAlign[6] = {0, 1, 0xFF, 0xFF, 0xFF, 0xFF};
s32 D_8007754C = 0;

// Tentative definitions (commons): the module reaches them through $gp.
D_80077B84_Entry* D_80077B84;
s32 D_800777D8;
s32 D_800779DC;
u16* D_800779C8;

#include "../functions/func_8001D878.c"
#include "../functions/func_8001D89C.c"
#include "../functions/func_8001D8D0.c"
#include "../functions/func_8001D8DC.c"
#include "../functions/func_8001D96C.c"
#include "../functions/func_8001D9B8.c"
#include "../functions/func_8001DA00.c"
#include "../functions/func_8001DA34.c"
#include "../functions/func_8001DA70.c"
#include "../functions/func_8001DAAC.c"
#include "../functions/func_8001DB68.c"
#include "../functions/func_8001DCE8.c"
#include "../functions/func_8001DE60.c"
#include "../functions/func_8001DED4.c"
#include "../functions/func_8001DF48.c"
#include "../functions/func_8001DF7C.c"
