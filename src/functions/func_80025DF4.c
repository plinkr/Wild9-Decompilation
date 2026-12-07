// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"
#include "frame.h"

void func_80025DF4(void) {
    D_80077B54 = 0;
    D_800777CC = 0;
    D_80077A68 = 0;
    D_80077940 = D_80077B08[g_DrawBufferIndex];
    D_800778F0 = D_80077AB0[g_DrawBufferIndex];
}
