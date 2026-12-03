// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"

void func_8001D878(D_80077B84_Entry* buffer) {
    D_80077B84 = buffer;
    if (buffer != NULL) {
        D_8007754C = 2;
    } else {
        D_8007754C = 0;
    }
}
