// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Waits for one of the four events in D_800778DC..D_800778EC, returns its
// index.
s32 func_800554C8(void) {
    while (1) {
        if (TestEvent(D_800778DC) == 1) {
            return 0;
        }
        if (TestEvent(D_800778E0) == 1) {
            return 1;
        }
        if (TestEvent(D_800778E8) == 1) {
            return 2;
        }
        if (TestEvent(D_800778EC) == 1) {
            return 3;
        }
    }
}
