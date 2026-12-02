// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"

void func_800226C4(void) {
    D_8006C388[1] = (D_8006C388[1] >> 2) - D_8006C388[1];
    if (D_80077588 > 0) {
        D_80077588--;
    }
    if (D_80077588 < 0) {
        D_80077588++;
    }
}
