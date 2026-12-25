// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBCD C_003.OBJ.
// Ported from psy-q-decomp src/cd/c_003.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

static volatile u8* s_C003Hadr0 = (volatile u8*)0x1F801800;
static volatile u8* s_C003Hadr1 = (volatile u8*)0x1F801801;
static volatile u8* s_C003Hadr2 = (volatile u8*)0x1F801802;
static volatile u8* s_C003Hadr3 = (volatile u8*)0x1F801803;

void StUnSetRing(void) {
    EnterCriticalSection();
    if (DS_active == 1) {
        DsDataCallback(NULL);
        DsReadyCallback(NULL);
    } else {
        CdDataCallback(NULL);
        CdReadyCallback(NULL);
    }
    *s_C003Hadr0 = 0;
    *s_C003Hadr3 = 0;
    ExitCriticalSection();
}
