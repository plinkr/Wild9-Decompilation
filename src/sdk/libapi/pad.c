// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBAPI PAD.OBJ.
// PAD_init, InitPAD, SetPatchPad and _Pad1: Ported from
// eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libapi_pad_1.c,
// libapi_pad_3.c and libapi_pad_4.c (MIT, (c) 2026 Bash Alarmist). The data,
// _IsVSync and the names of the static functions and of the parameters: Ported
// from psy-q-decomp src/api/pad.c (MIT, (c) 2024 the psy-q-decomp
// contributors). Both derive from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "psyq/libpad.h"

static s32 SetPatchPad(void);
static s32 RemovePatchPad(void);
static s32 _Pad1(void);
static s32 _IsVSync(void);

static s32 s_InitPadFlag = 0;
static volatile PadSio* s_Sio = (volatile PadSio*)0x1F801040;
static volatile PadIntr* s_Intc = (volatile PadIntr*)0x1F801070;

// The entry the object puts in the kernel's interrupt queue 1.
static PadIntRP s_PadPatch;

void SetInitPadFlag(s32 flag) { s_InitPadFlag = flag; }

s32 ReadInitPadFlag(void) { return s_InitPadFlag; }

s32 PAD_init(s32 mode, s32* table, s32 arg2, s32 arg3) {
    _remove_ChgclrPAD();
    EnterCriticalSection();
    _patch_pad();
    ExitCriticalSection();
    ChangeClearPAD(0);
    SetPatchPad();
    PAD_init2(mode, table, arg2, arg3);
    s_InitPadFlag = 1;
    return 1;
}

s32 InitPAD(char* bufA, s32 lenA, char* bufB, s32 lenB) {
    _remove_ChgclrPAD();
    EnterCriticalSection();
    _patch_pad();
    ExitCriticalSection();
    ChangeClearPAD(0);
    SetPatchPad();
    InitPAD2(bufA, lenA, bufB, lenB);
    s_InitPadFlag = 1;
    return 1;
}

s32 StartPAD(void) {
    StartPAD2();
    ChangeClearPAD(0);
    EnablePAD();
    return 1;
}

void StopPAD(void) {
    DisablePAD();
    StopPAD2();
    RemovePatchPad();
    s_InitPadFlag = 0;
}

static inline void _SetVsync(void) {
    s_PadPatch.func2 = _Pad1;
    s_PadPatch.func1 = _IsVSync;
    s_PadPatch.next = 0;
    s_PadPatch.unk_0c = 0;
}

static s32 SetPatchPad(void) {
    EnterCriticalSection();
    _SetVsync();
    SysDeqIntRP(1, &s_PadPatch);
    SysEnqIntRP(1, &s_PadPatch);
    ExitCriticalSection();
    return 1;
}

static s32 RemovePatchPad(void) {
    EnterCriticalSection();
    SysDeqIntRP(1, &s_PadPatch);
    ExitCriticalSection();
    return 1;
}

static inline void pad_wait(volatile s32 n) {
    while (--n != -1) {
    }
}

static s32 _Pad1(void) {
    s_Sio->ctrl = 0;
    pad_wait(10);
    return 0;
}

static s32 _IsVSync(void) {
    if (!(s_Intc->mask & PAD_INTR_VBLANK) ||
        !(s_Intc->stat & PAD_INTR_VBLANK)) {
        return 0;
    }
    return 1;
}
