// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

s32 func_800522A4(s32 delta) {
    D_8007B350.vars.unk2E4 += delta;
    if (D_8007B350.vars.unk2E4 < 500) {
        D_8007B350.vars.unk2E4 = 500;
    } else if (D_8007B350.vars.unk2E4 >= 1000) {
        D_8007B350.vars.unk2E4 = 1000;
        D_8007B350.vars.rigRedBeam = 1;
    }
    if (D_8007B350.vars.unk2E0 > D_8007B350.vars.unk2E4) {
        D_8007B350.vars.unk2E0 = D_8007B350.vars.unk2E4;
    }
    return D_8007B350.vars.unk2E0;
}
