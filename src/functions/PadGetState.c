// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padentry_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Returns the connection state of the controller on `port`.
 */
s32 PadGetState(s32 port) {
    PadInfo* p = D_80076440(port);

    if (p->cmd_queued != 0 || p->cmd_taken != 0 ||
        (p != p->head && p->unk_39 != 0) || *p->rx_buf != 0) {
        // Merging cases 2 and 3 does not match.
        switch (p->state) {
        case 2:
            return 1;
        case 3:
            return 1;
        case 6:
            return 4;
        }
    }
    return p->state;
}
