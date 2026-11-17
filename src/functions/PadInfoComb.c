// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padentry_2.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Returns which actuators of the controller on `port` may run together.
 */
s32 PadInfoComb(s32 port, s32 listno, s32 offs) {
    PadInfo* p = D_80076440(port);
    PadCombInfo* comb;

    if (listno < 0) {
        return p->comb_num;
    }
    if (listno < p->comb_num) {
        comb = &p->comb_table[listno];
        if (offs < 0) {
            return comb->num;
        }
        if (offs < comb->num) {
            return comb->list[offs];
        }
    }
    return 0;
}
