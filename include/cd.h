// SPDX-License-Identifier: AGPL-3.0-or-later

// The cd module (src/game/cd.c): reading a file, or a range of it, from the CD
// or from the host's file server, one read at a time, started by FileRead or
// CddBlockRead and polled with FileReadPoll.

#ifndef WILD9_CD_H
#define WILD9_CD_H

#include "types.h"

// g_FileReadFlags.
#define FILE_READ_DONE 0x1
#define FILE_READ_ERROR 0x2
#define FILE_READ_PAUSED 0x4
#define FILE_READ_ACTIVE 0x8
#define FILE_READ_FROM_CD 0x10

extern u8* g_PcPathPrefix;
extern s32 g_FileReadFlags;

void CdReadReadyCallback(u8 intr, u8* result);
s32 CdReadFinish(void);
s32 CdReadRetry(void);
s32 CdReadResume(void);
s32 CdReadPoll(void);
u8* CdFileReadByName(u8* name, u8* buf, s32 size);
s32 PcReadFinish(void);
u8* PcFileReadByName(u8* name, u8* buf, s32 size);
s32 PcReadPoll(void);
s32 FileReadProgress(void);
void* FileRead(u8* name, u8* buf, s32 size);
void* CddBlockRead(u8* name, s32* offsets, s32 index);
s32 FileReadPoll(void);

#endif
