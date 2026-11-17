// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padentry_2.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Returns one item of the mode information of the controller on `port`.
 */
s32 PadInfoMode(s32 port, s32 term, s32 offs) {
    PadInfo* p = D_80076440(port);

    switch (term) {
    case 1:
        return p->cur_id;
    case 2:
        return p->cur_ex_id;
    case 3:
        return p->cur_ex_offs;
    case 4:
        if (offs < 0) {
            return p->id_num;
        }
        if (offs < p->id_num) {
            return p->id_table[offs];
        }
        break;
    case 100:
        return p->fail_count;
    }
    return 0;
}
