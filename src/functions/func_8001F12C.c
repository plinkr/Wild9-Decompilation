// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_8001F12C(void) {
    D_8007B1B8[0] = 1;
    D_8007B1B8[1] = 0x2B;
    *(s16*)&D_8007B1B8[4] = -8 - *(s16*)&D_8007B1B8[6] * 15;
}
