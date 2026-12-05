// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBAPI COUNTER.OBJ as one translation unit (UNITS in the Makefile).

#include "types.h"
#include "functions.h"
#include "globals.h"

// D_800741B8[1] is the interrupt mask register and D_800741C0 each counter's
// bit in it. Global, not `static`: the function files still build on their
// own against the externs of globals.h.
volatile s32* D_800741B8 = (volatile s32*)0x1F801070;
volatile Counter* D_800741BC = (volatile Counter*)0x1F801100;
s32 D_800741C0[4] = {0x10, 0x20, 0x40, 0x1};

#include "../../functions/SetRCnt.c"
#include "../../functions/GetRCnt.c"
#include "../../functions/StartRCnt.c"
#include "../../functions/StopRCnt.c"
#include "../../functions/ResetRCnt.c"
