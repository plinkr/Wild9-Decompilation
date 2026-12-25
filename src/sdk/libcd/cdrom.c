// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBCD CDROM.OBJ.
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libcd_cdrom.c
// (MIT, (c) 2026 Bash Alarmist). The data: Ported from psy-q-decomp
// src/cd/cdrom.c and src/cd/c_002.h (MIT, (c) 2024 the psy-q-decomp
// contributors). Both derive from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

// The CD-ROM registers. Nothing here reads these pointers.
static volatile u8* s_CdromHadr0 = (volatile u8*)0x1F801800;
static volatile u8* s_CdromHadr1 = (volatile u8*)0x1F801801;
static volatile u8* s_CdromHadr2 = (volatile u8*)0x1F801802;
static volatile u8* s_CdromHadr3 = (volatile u8*)0x1F801803;

// The state of the stream library. Not static: the PsyQ signatures list these
// as external symbols.
StHEADER* StRingAddr; // StRingSize headers, then the 2016 bytes of each slot
u32* StRingBase;      // where the data of the current sector goes
s32 StRgb24;          // the frames are 24 bit
u32* StEmu_Addr;      // memory to take the sectors from instead of the disc
s32 StEmu_Idx;        // the next sector there
volatile s32 StRingSize;
s32 StRingIdx1;   // the slot of the next sector
s32 StRingIdx2;   // the first slot of the frame being read
s32 StRingIdx3;   // the slot StGetNext looks at
s32 StSTART_FLAG; // StStartFrame has not come yet
u32 StStartFrame;
u32 StEndFrame;
s32 StFinalSector;   // the last sector of a frame is in transfer
u32 Stframe_no;      // the frame being read, 0 between frames
s16 Stsector_offset; // the sector expected next in it
s32 StCdIntrFlag;    // StCdInterrupt left a sector for later
s32 StCHANNEL;       // CChannel for the next frame
s32 CChannel;        // the channel the sectors must have

void StSetRing(u32* ring_addr, u32 ring_size) {
    StRingAddr = (StHEADER*)ring_addr;
    StRingSize = ring_size;
    StClearRing();
}
