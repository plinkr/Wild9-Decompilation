// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"

// Skips the instruction at the D_8007782C stream.
void func_8003BF84(void) {
    if (*D_8007782C >= 0xBC) {
        D_80077558++;
        return;
    }
    D_8007782C += D_8006E8C8[*D_8007782C].size;
}
