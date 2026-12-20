// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"

void func_80045F5C(void) {
    s32 i;
    EntityData* data;

    for (i = 0; i < 15; i++) {
        if (D_80077750[i] != NULL) {
            data = D_80077750[i]->data;
            data->flags.half[0] |= 0x14;
        }
        D_80077750[i] = NULL;
        D_80077820[i] = i * 0x540;
    }
    D_80077820[15] = 0x4EC0;
    D_80077A3C = 0;
    D_800777BC = 0;
    if (D_80077970 != NULL) {
        D_80077BA0 = (s32*)(D_80077970[D_80077A3C++] + D_80077884);
    }
    D_800778CC = 1;
    D_80077B58 = 0;
    D_80077BFC = 0;
}
