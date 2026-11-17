// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libpad_padcmd.c
// (MIT, (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

void _padSetCmd(PadInfo* p, s32 cmd, u8* data, s32 len) {
    p->cmd_queued = cmd;
    p->cmd_data = data;
    p->cmd_len = len;
}
