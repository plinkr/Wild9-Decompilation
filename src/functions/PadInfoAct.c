// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padentry_2.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Returns one item (`term`) of actuator `actno` of the controller on `port`,
 * or the number of actuators when `actno` is negative.
 */
s32 PadInfoAct(s32 port, s32 actno, s32 term) {
    PadInfo* p = D_80076440(port);
    PadActInfo* act;

    if (actno < 0) {
        return p->act_num;
    }
    if (actno < p->act_num) {
        act = &p->act_table[actno];
        switch (term) {
        case 1:
            return act->func;
        case 2:
            return act->sub;
        case 3:
            return act->size;
        case 4:
            return act->curr;
        case 5:
            return act->sign;
        }
    }
    return 0;
}
