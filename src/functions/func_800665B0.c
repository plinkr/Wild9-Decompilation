// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libpad_padcmd.c
// (MIT, (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

void func_800665B0(PadInfo* p, s32 combno) {
    p->cmd_param = combno;
    p->cmd_queued = 0x47;
    p->cmd_data = &p->cmd_param;
    p->cmd_len = 1;
}
