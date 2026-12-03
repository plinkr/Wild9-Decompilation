// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

s32 func_8001C694(void) {
    s32 result;

    if (!(D_80077894 & 8)) {
        return -1;
    }
    do {
        while (CdControl(9, NULL, NULL) != 1) {
        }
        while ((result = CdSync(1, NULL)) == 0) {
        }
    } while (result != 2);
    CdReadyCallback(NULL);
    D_80077894 = 0;
    return D_800777DC;
}
