// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Returns -1 while D_8007B2E8 is set. Otherwise converts the value after the
 * one CdPosToInt reads from D_8007AAE0 into `loc` with CdIntToPos and
 * returns D_8007AAE4.
 */
s32 StGetBackloc(CdlLOC* loc) {
    if (D_8007B2E8 != 0) {
        return -1;
    }
    CdIntToPos(CdPosToInt(&D_8007AAE0) + 1, loc);
    return D_8007AAE4;
}
