// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

s32 func_8001CDB0(void) {
    s32 size;

    if (D_80077528 == -1) {
        return -1;
    }
    if (!(D_80077894 & 8)) {
        return -1;
    }
    size = D_800777DC - D_80077BB4;
    if (size > 0x1000B4) {
        size = 0x1000B4;
    }
    while (PCread(D_80077528, (char*)(D_80077B80 + D_80077BB4), size) != size) {
        while (PClseek(D_80077528, D_800778F4 + D_80077BB4, 0) !=
               D_800778F4 + D_80077BB4) {
        }
    }
    D_80077BB4 += size;
    if (D_80077BB4 < D_800777DC) {
        return 0;
    }
    return func_8001CB6C();
}
