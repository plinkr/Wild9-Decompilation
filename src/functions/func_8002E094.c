// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_8002E094(void* arg0) {
    s32* base = D_8007B350;

    base[0x3E0 / 4] +=
        10 + ((M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void**, 0x44), void**, 0x10),
                         u16*, 0x25E) &
               0x7FF) >>
              6);
}
