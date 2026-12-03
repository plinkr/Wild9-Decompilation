// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"

s32 func_80042A70(void) {
    s32 i;

    for (i = D_80077B24; i < D_80077A44->count; i++) {
        if (D_80077848[i] == 1 && D_80077A0C[i] != 0x200) {
            D_80077B24 = i + 1;
            return i;
        }
    }
    D_80077B24 = i;
    return -1;
}
