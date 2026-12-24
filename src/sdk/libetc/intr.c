// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBETC INTR.OBJ. Its string literals replace the labels D_80069158,
// D_8006918C and D_800691A8 (config/unit_labels.txt).
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libetc_intr_1.c and libetc_intr_2.c (MIT,
// (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.
// The data and the names of the static functions: Ported from psy-q-decomp
// src/etc/intr.c (MIT, (c) 2024 the psy-q-decomp contributors).

#include "types.h"
#include "functions.h"
#include "psyq/libetc.h"

static IntrEnv* startIntr(void);
static void trapIntr(void);
static IntrHandler setIntr(s32 irq, IntrHandler handler);
static IntrEnv* stopIntr(void);
static IntrEnv* restartIntr(void);
static void memclrIntr(void* ptr, s32 count);

// Nothing reads it.
static char s_Copyright[] =
    "Library Programs (c) 1993-1997 Sony Computer Entertainment Inc., All "
    "Rights Reserved.";

static IntrEnv s_IntrEnv = {0};

// ResetCallback to RestartCallback go through this table. startIntr fills in
// the two callbacks left at 0, which INTR_DMA.OBJ and INTR_VB.OBJ return.
static IntrCallbacks s_CallbackTable = {
    "$Id: intr.c,v 1.76 1997/02/12 12:45:05 makoto Exp $",
    0,
    setIntr,
    startIntr,
    stopIntr,
    0,
    restartIntr,
    &s_IntrEnv,
};
static IntrCallbacks* s_CallbackTablePtr = &s_CallbackTable;

static volatile u16* s_IntrStatus = (volatile u16*)0x1F801070;
static volatile u16* s_IntrMask = (volatile u16*)0x1F801074;
static volatile s32* s_DmaControl = (volatile s32*)0x1F8010F0;

// Times in a row trapIntr ended with an interrupt still pending.
static s32 s_IntrTimeoutCount = 0;

void ResetCallback(void) { s_CallbackTablePtr->ResetCallback(); }

void InterruptCallback(s32 irq, void* callback) {
    s_CallbackTablePtr->InterruptCallback(irq, callback);
}

void* DMACallback(s32 dma, void* callback) {
    return s_CallbackTablePtr->DMACallback(dma, callback);
}

void* VSyncCallback(void (*f)(void)) {
    return s_CallbackTablePtr->VSyncCallbacks(4, f);
}

void VSyncCallbacks(s32 ch, void* callback) {
    s_CallbackTablePtr->VSyncCallbacks(ch, callback);
}

void StopCallback(void) { s_CallbackTablePtr->StopCallback(); }

void RestartCallback(void) { s_CallbackTablePtr->RestartCallback(); }

s32 CheckCallback(void) { return s_IntrEnv.inInterrupt; }

u16 GetIntrMask(void) { return *s_IntrMask; }

s32 SetIntrMask(s32 value) {
    s32 old = *s_IntrMask;

    *s_IntrMask = value;
    return old;
}

static IntrEnv* startIntr(void) {
    if (s_IntrEnv.interruptsInitialized) {
        return 0;
    }
    *s_IntrStatus = *s_IntrMask = 0;
    *s_DmaControl = 0x33333333;
    memclrIntr(&s_IntrEnv, sizeof(s_IntrEnv) / sizeof(s32));
    if (setjmp(s_IntrEnv.buf) != 0) {
        trapIntr();
    }
    s_IntrEnv.buf[1] = (s32)&s_IntrEnv.stack[1004];
    HookEntryInt(s_IntrEnv.buf);
    s_IntrEnv.interruptsInitialized = 1;
    s_CallbackTablePtr->VSyncCallbacks = startIntrVSync();
    s_CallbackTablePtr->DMACallback = startIntrDMA();
    _96_remove(s_CallbackTablePtr);
    ExitCriticalSection();
    return &s_IntrEnv;
}

static void trapIntr(void) {
    s32 i;
    u16 mask;

    if (!s_IntrEnv.interruptsInitialized) {
        printf("unexpected interrupt(%04x)\n", *s_IntrStatus);
        ReturnFromException();
    }
    s_IntrEnv.inInterrupt = 1;
    while ((mask = (s_IntrEnv.enabledInterruptsMask & *s_IntrStatus) &
                   *s_IntrMask) != 0) {
        for (i = 0; (mask != 0) && (i < 11); i++, mask >>= 1) {
            if (mask & 1) {
                *s_IntrStatus = ~(1 << i);
                if (s_IntrEnv.handlers[i] != 0) {
                    s_IntrEnv.handlers[i]();
                }
            }
        }
    }
    if (*s_IntrStatus & *s_IntrMask) {
        if (s_IntrTimeoutCount++ > 0x800) {
            printf("intr timeout(%04x:%04x)\n", *s_IntrStatus, *s_IntrMask);
            s_IntrTimeoutCount = 0;
            *s_IntrStatus = 0;
        }
    } else {
        s_IntrTimeoutCount = 0;
    }
    s_IntrEnv.inInterrupt = 0;
    ReturnFromException();
}

static IntrHandler setIntr(s32 irq, IntrHandler handler) {
    IntrHandler prev = s_IntrEnv.handlers[irq];
    s32 mask;

    if ((handler != prev) && s_IntrEnv.interruptsInitialized) {
        mask = *s_IntrMask;
        *s_IntrMask = 0;
        if (handler != 0) {
            s_IntrEnv.handlers[irq] = handler;
            mask |= 1 << irq;
            s_IntrEnv.enabledInterruptsMask |= 1 << irq;
        } else {
            s_IntrEnv.handlers[irq] = 0;
            mask &= ~(1 << irq);
            s_IntrEnv.enabledInterruptsMask &= ~(1 << irq);
        }
        if (irq == 0) {
            ChangeClearPAD(handler == 0);
            ChangeClearRCnt(3, handler == 0);
        }
        if (irq == 4) {
            ChangeClearRCnt(0, handler == 0);
        }
        if (irq == 5) {
            ChangeClearRCnt(1, handler == 0);
        }
        if (irq == 6) {
            ChangeClearRCnt(2, handler == 0);
        }
        *s_IntrMask = mask;
    }
    return prev;
}

static IntrEnv* stopIntr(void) {
    if (!s_IntrEnv.interruptsInitialized) {
        return 0;
    }
    EnterCriticalSection();
    s_IntrEnv.savedMask = *s_IntrMask;
    s_IntrEnv.savedPcr = *s_DmaControl;
    *s_IntrStatus = *s_IntrMask = 0;
    *s_DmaControl &= 0x77777777;
    ResetEntryInt();
    s_IntrEnv.interruptsInitialized = 0;
    return &s_IntrEnv;
}

static IntrEnv* restartIntr(void) {
    if (s_IntrEnv.interruptsInitialized) {
        return 0;
    }
    HookEntryInt(s_IntrEnv.buf);
    s_IntrEnv.interruptsInitialized = 1;
    *s_IntrMask = s_IntrEnv.savedMask;
    *s_DmaControl = s_IntrEnv.savedPcr;
    ExitCriticalSection();
    return &s_IntrEnv;
}

// memclr in psy-q-decomp. INTR_VB.OBJ and INTR_DMA.OBJ have their own copies.
static void memclrIntr(void* ptr, s32 count) {
    s32 i;
    s32* dst = ptr;

    for (i = count - 1; i != -1; i--) {
        *dst++ = 0;
    }
}
