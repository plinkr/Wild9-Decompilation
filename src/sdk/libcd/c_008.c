// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBCD C_008.OBJ.
// Ported from psy-q-decomp src/cd/c_008.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

// The CD-ROM registers. Nothing here reads these pointers.
static volatile u8* s_C008Hadr0 = (volatile u8*)0x1F801800;
static volatile u8* s_C008Hadr1 = (volatile u8*)0x1F801801;
static volatile u8* s_C008Hadr2 = (volatile u8*)0x1F801802;
static volatile u8* s_C008Hadr3 = (volatile u8*)0x1F801803;

void init_ring_status(u32 first, u32 count) {
    u32 i;
    u32* entry;

    for (i = 0; i < count; i++) {
        // One word store clears `id` and `type`. Without the local it does
        // not match.
        entry = (u32*)&StRingAddr[i + first];
        *entry = 0;
    }
}
