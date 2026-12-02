// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"

void func_80022210(void) {
    D_8007799C = D_8006FE08[(D_8007755C << 5) & 0xFE0] >> 24;
    D_80077A58 = -(D_8006FE08[(D_8007755C << 3) & 0xFF8] >> 16) >> 4;
}
