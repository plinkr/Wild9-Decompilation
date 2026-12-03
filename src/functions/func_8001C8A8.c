// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

s32 func_8001C8A8(void) {
    if (!(D_80077894 & 8)) {
        return -1;
    }
    if (D_80077894 & 2) {
        return func_8001C7EC();
    }
    switch (CdSync(1, NULL)) {
    case 0:
    case 2:
        break;
    case 5:
    default:
        return func_8001C7EC();
    }
    if (D_80077BB4 < D_800777DC) {
        return 0;
    }
    return func_8001C694();
}
