// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"
#include "frame.h"

void func_80022210(void) {
    D_8007799C = D_8006FE08[(g_LogicFrameCount << 5) & 0xFE0] >> 24;
    D_80077A58 = -(D_8006FE08[(g_LogicFrameCount << 3) & 0xFF8] >> 16) >> 4;
}
