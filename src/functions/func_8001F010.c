// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8001F010(void) {
    if (D_8007B350.vars.unk308 == 0) {
        D_8007755C++;
    }
    D_80077560 = (D_80077560 + 1) & 1;
    D_80077948 = &D_8007D2C0[D_80077560];
    D_800779A4[0] = D_80077A78[D_80077560];
    ClearOTagR(D_800779A4[0], 0x400);
}
