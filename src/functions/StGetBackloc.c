// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 StGetBackloc(CdlLOC* loc) {
    if (D_8007B2E8 != 0) {
        return -1;
    }
    CdIntToPos(CdPosToInt(&D_8007AAE0) + 1, loc);
    return D_8007AAE4;
}
