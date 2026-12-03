// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Waits for one of the four events in D_800778F8..D_8007790C, returns its
// index.
s32 func_80055410(void) {
    while (1) {
        if (TestEvent(D_800778F8) == 1) {
            return 0;
        }
        if (TestEvent(D_80077900) == 1) {
            return 1;
        }
        if (TestEvent(D_80077908) == 1) {
            return 2;
        }
        if (TestEvent(D_8007790C) == 1) {
            return 3;
        }
    }
}
