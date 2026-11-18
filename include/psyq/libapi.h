// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/include/psyq_private.h (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#ifndef WILD9_PSYQ_LIBAPI_H
#define WILD9_PSYQ_LIBAPI_H

#include "types.h"

#define RCntMdSC 0x0001
#define RCntMdGATE 0x0010
#define RCntMdINTR 0x1000

// One root counter's registers at 0x1F801100 + 0x10 * n.
typedef struct {
    u16 rootCounter; /* 0x00 */
    u16 pad_02;      /* 0x02 */
    s16 mode;        /* 0x04 */
    u16 pad_06;      /* 0x06 */
    u16 target;      /* 0x08 */
    u16 pad_0a;      /* 0x0A */
    u32 pad_0c;      /* 0x0C */
} Counter;

#endif
