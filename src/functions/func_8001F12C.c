// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8001F12C(void) {
    D_8007B1B8->unk0 = 1;
    D_8007B1B8->unk1 = 0x2B;
    D_8007B1B8->unk4 = -8 - D_8007B1B8->unk6 * 15;
}
