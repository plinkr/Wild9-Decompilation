// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

// Clears the four events in D_800778F8..D_8007790C by testing them.
void func_80055480(void) {
    TestEvent(D_800778F8);
    TestEvent(D_80077900);
    TestEvent(D_80077908);
    TestEvent(D_8007790C);
}
