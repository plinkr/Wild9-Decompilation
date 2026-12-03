// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

// Adds `delta` to D_8007B350.vars.unk2E0, clamped to 0..unk2E4.
s32 func_80052258(s32 delta) {
    D_8007B350.vars.unk2E0 += delta;
    if (D_8007B350.vars.unk2E0 < 0) {
        D_8007B350.vars.unk2E0 = 0;
    } else if (D_8007B350.vars.unk2E0 > D_8007B350.vars.unk2E4) {
        D_8007B350.vars.unk2E0 = D_8007B350.vars.unk2E4;
    }
    return D_8007B350.vars.unk2E0;
}
