// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_8001F0D4(void) {
    M2C_FIELD(D_8007B1B8, u8*, 0) = 0;
    M2C_FIELD(D_8007B1B8, s16*, 2) = 0;
    func_8001F100();
}
