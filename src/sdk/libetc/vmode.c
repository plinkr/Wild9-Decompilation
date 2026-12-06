// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBETC VMODE.OBJ.

#include "types.h"
#include "functions.h"

static s32 D_80075418 = 0;

s32 SetVideoMode(s32 mode) {
    s32 old = D_80075418;

    D_80075418 = mode;
    return old;
}

s32 GetVideoMode(void) { return D_80075418; }
