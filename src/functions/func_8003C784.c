// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "rng.h"

void func_8003C784(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        D_8007D198[i] = -(RngNext() & 0x20);
    }
}
