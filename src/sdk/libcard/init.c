// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBCARD INIT.OBJ.
// InitCARD, StartCARD and the declaration of the version record: Ported from
// psy-q-decomp src/card/init.c (MIT, (c) 2024 the psy-q-decomp contributors),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

// The version record of the library ("Ps", library 3, 4.2), which nothing
// reads: __ps_libinfo__ in psy-q-decomp.
static s32 D_80075F34[2] = {0x21037350, 0x004237AD};

void InitCARD(s32 val) {
    ChangeClearPAD(0);
    EnterCriticalSection();
    if (!ReadInitPadFlag()) {
        val = 0;
    }
    InitCARD2(val);
    _copy_memcard_patch();
    _patch_card();
    _patch_card2();
    ExitCriticalSection();
}

void StartCARD(void) {
    EnterCriticalSection();
    StartCARD2();
    ChangeClearPAD(0);
    ExitCriticalSection();
}

void StopCARD(void) {
    StopCARD2();
    _ExitCard();
}
