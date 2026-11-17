// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libpad_padcmd.c
// (MIT, (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

/**
 * Returns the bytes the controller's ID, actuator and combination tables need.
 */
s32 _padGetActSize(PadInfo* p) {
    return 4 + ((p->id_num + 1) >> 1) * 4 +
           ((p->act_num * sizeof(PadActInfo) + 3) >> 2) * 4 + p->comb_size;
}
