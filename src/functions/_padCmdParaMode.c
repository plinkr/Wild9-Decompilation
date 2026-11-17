// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libpad_padcmd.c
// (MIT, (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

void _padCmdParaMode(PadInfo* p, s32 mode) {
    p->cmd_param = mode;
    p->cmd_queued = 0x43;
    p->cmd_data = &p->cmd_param;
    p->cmd_len = 1;
}
