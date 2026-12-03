// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_800521DC(void) {
    memset((s8*)&D_8007B2F0, 0, sizeof(D_8007B2F0));
    memset((s8*)D_8007D2B0, 0, sizeof(D_8007D2B0));
    memset((s8*)D_80080F28, 0, sizeof(D_80080F28));
    D_8007B2F0.unk8.unk10 = 11;
    D_8007B350.vars.unk2E0 = 500;
    D_8007B350.vars.unk2E4 = 500;
    D_8007793C = 0;
}
