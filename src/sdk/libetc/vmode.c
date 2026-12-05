// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBETC VMODE.OBJ as one translation unit (UNITS in the Makefile).

#include "types.h"
#include "globals.h"

// Global, not `static`: the function files still build on their own against
// the extern of globals.h.
s32 D_80075418 = 0;

#include "../../functions/SetVideoMode.c"
#include "../../functions/GetVideoMode.c"
