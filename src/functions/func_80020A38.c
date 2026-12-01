// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

// Keeps the first value received and counts every call.
void func_80020A38(u8* data) {
    if (D_800778C4 == NULL) {
        D_800778C4 = data;
    }
    D_80077810++;
}
