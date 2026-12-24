// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/include/psyq_private.h (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#ifndef WILD9_PSYQ_LIBETC_H
#define WILD9_PSYQ_LIBETC_H

#include "types.h"

typedef void (*Callback)();
typedef void (*IntrHandler)(void);

// State of the interrupt dispatcher (libetc INTR.OBJ).
typedef struct {
    u16 interruptsInitialized; /* 0x000 */
    u16 inInterrupt;           /* 0x002 */
    IntrHandler handlers[11];  /* 0x004 */
    u16 enabledInterruptsMask; /* 0x030 */
    u16 savedMask;             /* 0x032 */
    s32 savedPcr;              /* 0x034 */
    s32 buf[12];               /* 0x038 jmp_buf given to HookEntryInt */
    s32 stack[0x400];          /* 0x068 */
} IntrEnv;

// The callback table the libetc entry points jump through (INTR.OBJ).
typedef struct {
    char* rcsid;                                                    /* 0x00 */
    Callback (*DMACallback)(s32 dma, Callback func);                /* 0x04 */
    IntrHandler (*InterruptCallback)(s32 irq, IntrHandler handler); /* 0x08 */
    IntrEnv* (*ResetCallback)(void);                                /* 0x0C */
    IntrEnv* (*StopCallback)(void);                                 /* 0x10 */
    Callback (*VSyncCallbacks)(s32 ch, Callback func);              /* 0x14 */
    IntrEnv* (*RestartCallback)(void);                              /* 0x18 */
    IntrEnv* intrEnv;                                               /* 0x1C */
} IntrCallbacks;

#endif
