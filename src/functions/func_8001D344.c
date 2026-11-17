// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_8001D344(void) {
    if (!(D_80077538 & 0x10)) {
        CdControl(0xB, 0, 0);
        D_80077538 |= 0x10;
    }
}
