// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Polls the events of D_800778F8..D_8007790C once and returns the index of
// the one that fired; otherwise maps the card status of D_800776C8.
s32 func_80055B98(void) {
    s32 status;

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
    status = _card_status(D_800776C8);
    if (status == 1) {
        return 6;
    }
    if (status == 0x11) {
        _card_wait(D_800776C8);
        return 2;
    }
    if (status == 0x21) {
        _card_wait(D_800776C8);
        return 1;
    }
    return 7;
}
