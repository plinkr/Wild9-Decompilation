// SPDX-License-Identifier: AGPL-3.0-or-later
// The cd module (CdReadReadyCallback to FileReadPoll): reading a file, or a
// range of it, into memory from the CD (CdSearchFile, then CdlReadS sector by
// sector in a ready callback) or from the host's file server (PCopen), one
// read at a time.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "cd.h"
#include "music.h"
#include "psyq/libcd.h"
#include "heap.h"

#define CD_SECTOR_SIZE 2048
// The sectors that hold `bytes` bytes.
#define CD_SECTORS(bytes) (((bytes) + 0x7FF) >> 11)
#define CD_READ_RETRIES 8
#define FILE_NAME_MAX 64
#define PC_PATH_MAX 128

u8* g_PcPathPrefix = NULL;
static s32 s_PcFile = -1;
s32 g_FileReadSize;
s32 g_FileReadFlags;
s32 g_FileReadStart;
s32 g_CdReadRetries;
s32 g_FileReadEnd;
u8* g_FileReadBuffer;
s32 g_FileReadPos;
CdlFILE g_CdFile;
char g_FileReadName[FILE_NAME_MAX + 1];

// Copies each sector of g_CdFile into g_FileReadBuffer and pauses the drive
// when the file is in or a sector is not the next one.
void CdReadReadyCallback(u8 intr, u8* result) {
    CdlLOC header[3]; // the sector's header and subheader
    s32 pos;

    if (!(g_FileReadFlags & (FILE_READ_DONE | FILE_READ_ERROR))) {
        if (intr == CdlDataReady) {
            CdGetSector(header, 3);
            pos = CdPosToInt(header);
            if (pos != CdPosToInt(&g_CdFile.pos) + CD_SECTORS(g_FileReadPos)) {
                g_FileReadFlags |= FILE_READ_ERROR;
            } else {
                CdGetSector(
                    g_FileReadBuffer + g_FileReadPos, CD_SECTOR_SIZE / 4);
                g_FileReadPos += CD_SECTOR_SIZE;
            }
        } else {
            g_FileReadFlags |= FILE_READ_ERROR;
        }
        if (g_FileReadPos >= g_FileReadSize) {
            g_FileReadFlags |= FILE_READ_DONE;
        }
        if (!(g_FileReadFlags & (FILE_READ_DONE | FILE_READ_ERROR))) {
            return;
        }
    }
    if (!(g_FileReadFlags & FILE_READ_PAUSED)) {
        CdControl(CdlPause, NULL, NULL);
        g_FileReadFlags |= FILE_READ_PAUSED;
    }
}

// Pauses the drive, ends the read and returns its size.
s32 CdReadFinish(void) {
    s32 status;

    if (!(g_FileReadFlags & FILE_READ_ACTIVE)) {
        return -1;
    }
    do {
        while (CdControl(CdlPause, NULL, NULL) != 1) {
        }
        while ((status = CdSync(1, NULL)) == CdlNoIntr) {
        }
    } while (status != CdlComplete);
    CdReadyCallback(NULL);
    g_FileReadFlags = 0;
    return g_FileReadSize;
}

// Called after a failed command: reinitializes the drive, at most
// CD_READ_RETRIES times per file, and ends the read with -1 after that.
// The retries are gotos in this module, not loops: the ROM loads the CdSync
// results 2 and 5 again before each wait, which GCC hoists out of a loop.
s32 CdReadRetry(void) {
    u32 mode;
    s32 status;

    g_FileReadFlags = FILE_READ_ACTIVE | FILE_READ_FROM_CD;
retry:
    if (--g_CdReadRetries <= 0) {
        CdReadFinish();
        return -1;
    }
    CdInit();
    while (1) {
        status = CdSync(1, NULL);
        if (status == CdlComplete) {
            break;
        }
        if (status == CdlDiskError) {
            goto retry;
        }
    }
    mode = CdlModeSpeed | CdlModeSize1;
    if (CdControl(CdlSetmode, (u8*)&mode, NULL) != 1) {
        goto retry;
    }
    while (1) {
        status = CdSync(1, NULL);
        if (status == CdlComplete) {
            break;
        }
        if (status == CdlDiskError) {
            goto retry;
        }
    }
    CdReadyCallback(CdReadReadyCallback);
    return 0;
}

// Issues the read from the first sector not read yet.
s32 CdReadResume(void) {
    CdlLOC loc;
    s32 status;

    g_FileReadFlags &= ~(FILE_READ_ERROR | FILE_READ_PAUSED);
    goto read;
retry:
    if (CdReadRetry() < 0) {
        return -1;
    }
read:
    CdIntToPos(CdPosToInt(&g_CdFile.pos) + CD_SECTORS(g_FileReadPos), &loc);
    if (CdControl(CdlReadS, (u8*)&loc, NULL) != 1) {
        goto retry;
    }
    while (1) {
        status = CdSync(1, NULL);
        if (status == CdlComplete) {
            break;
        }
        if (status == CdlDiskError) {
            goto retry;
        }
    }
    return 0;
}

s32 CdReadPoll(void) {
    if (!(g_FileReadFlags & FILE_READ_ACTIVE)) {
        return -1;
    }
    if (g_FileReadFlags & FILE_READ_ERROR) {
        return CdReadResume();
    }
    switch (CdSync(1, NULL)) {
    case CdlNoIntr:
    case CdlComplete:
        break;
    case CdlDiskError:
    default:
        return CdReadResume();
    }
    if (g_FileReadPos < g_FileReadSize) {
        return 0;
    }
    return CdReadFinish();
}

// CD file reader: finds `name` (an ISO 9660 name ending in ";1"), narrows it
// to the range g_FileReadStart..g_FileReadEnd when one is set, points
// g_FileReadBuffer at `buf` or a new allocation and starts reading it through
// CdReadReadyCallback.
u8* CdFileReadByName(u8* name, u8* buf, s32 size) {
    u32 mode;
    s32 status;
    s32 i;

    if (g_FileReadFlags & FILE_READ_ACTIVE) {
        return NULL;
    }
    for (i = 0; i < FILE_NAME_MAX && name[i] != 0; i++) {
        g_FileReadName[i] = name[i];
    }
    g_FileReadName[i] = 0;
    g_CdReadRetries = CD_READ_RETRIES;
    g_FileReadPos = 0;
    g_FileReadFlags = FILE_READ_ACTIVE | FILE_READ_FROM_CD;
    goto setmode;
retry:
    if (CdReadRetry() < 0) {
        return NULL;
    }
setmode:
    mode = CdlModeSpeed | CdlModeSize1;
    if (CdControl(CdlSetmode, (u8*)&mode, NULL) != 1) {
        goto retry;
    }
    while (1) {
        status = CdSync(1, NULL);
        if (status == CdlComplete) {
            break;
        }
        if (status == CdlDiskError) {
            goto retry;
        }
    }
    if (CdSearchFile(&g_CdFile, g_FileReadName) == NULL) {
        goto retry;
    }
    while (1) {
        status = CdSync(1, NULL);
        if (status == CdlComplete) {
            break;
        }
        if (status == CdlDiskError) {
            goto retry;
        }
    }
    if (g_FileReadEnd != -1) {
        // Sony declares the size u_long; the ROM compares it signed (slt).
        if ((s32)g_CdFile.size < g_FileReadEnd) {
            g_FileReadFlags = 0;
            g_FileReadBuffer = NULL;
            return NULL;
        }
        g_CdFile.size = g_FileReadEnd - g_FileReadStart;
        CdIntToPos(CdPosToInt(&g_CdFile.pos) + CD_SECTORS(g_FileReadStart),
                   &g_CdFile.pos);
    }
    g_FileReadBuffer = buf;
    g_FileReadSize = g_CdFile.size;
    if (g_FileReadBuffer != NULL && size < g_FileReadSize) {
        g_FileReadFlags = 0;
        g_FileReadBuffer = NULL;
        return NULL;
    }
    if (buf == NULL) {
        g_FileReadBuffer = HeapAlloc((g_FileReadSize + 0x7FF) & ~0x7FF);
        if (g_FileReadBuffer == NULL) {
            g_FileReadFlags = 0;
            return NULL;
        }
    }
    CdReadyCallback(CdReadReadyCallback);
    if (CdReadResume() < 0) {
        if (buf == NULL) {
            HeapFree(g_FileReadBuffer);
        }
        g_FileReadFlags = 0;
        g_FileReadBuffer = NULL;
    }
    return g_FileReadBuffer;
}

s32 PcReadFinish(void) {
    s32 size = g_FileReadSize;

    if ((s_PcFile == -1) || !(g_FileReadFlags & FILE_READ_ACTIVE)) {
        return -1;
    }
    while (PCclose(s_PcFile) < 0) {
    }
    s_PcFile = -1;
    g_FileReadFlags = 0;
    return size;
}

// Host file reader: opens `name` with PCopen and sizes the range
// g_FileReadStart..g_FileReadEnd (the whole file when g_FileReadEnd is -1),
// then points g_FileReadBuffer at `buf` or a new allocation for PcReadPoll to
// fill.
u8* PcFileReadByName(u8* name, u8* buf, s32 size) {
    s32 i;

    if (s_PcFile != -1 || (g_FileReadFlags & FILE_READ_ACTIVE)) {
        return NULL;
    }
    for (i = 0; i < FILE_NAME_MAX && name[i] != 0; i++) {
        g_FileReadName[i] = name[i];
    }
    g_FileReadName[i] = 0;
    s_PcFile = PCopen(g_FileReadName, 0, 0);
    if (s_PcFile == -1) {
        return NULL;
    }
    g_FileReadFlags = (g_FileReadFlags | FILE_READ_ACTIVE) & ~FILE_READ_FROM_CD;
    // Rereads the size until three reads in a row agree. A goto, not a
    // do-while: the ROM's register choice (a0/a1 for the last read) needs the
    // reads outside a loop construct.
retry:
    g_FileReadSize = PClseek(s_PcFile, 0, 2) - g_FileReadStart;
    if (g_FileReadSize != PClseek(s_PcFile, 0, 2) - g_FileReadStart ||
        g_FileReadSize != PClseek(s_PcFile, 0, 2) - g_FileReadStart) {
        goto retry;
    }
    if (g_FileReadEnd != -1) {
        if (g_FileReadSize < g_FileReadEnd - g_FileReadStart) {
            PcReadFinish();
            return NULL;
        }
        g_FileReadSize = g_FileReadEnd - g_FileReadStart;
    }
    while (PClseek(s_PcFile, g_FileReadStart, 0) != g_FileReadStart) {
    }
    g_FileReadPos = 0;
    g_FileReadBuffer = buf;
    if (g_FileReadBuffer != NULL && size < g_FileReadSize) {
        PcReadFinish();
        g_FileReadBuffer = NULL;
        return NULL;
    }
    if (buf == NULL) {
        g_FileReadBuffer = HeapAlloc(g_FileReadSize);
        if (g_FileReadBuffer == NULL) {
            PcReadFinish();
        }
    }
    return g_FileReadBuffer;
}

s32 PcReadPoll(void) {
    s32 size;

    if (s_PcFile == -1) {
        return -1;
    }
    if (!(g_FileReadFlags & FILE_READ_ACTIVE)) {
        return -1;
    }
    size = g_FileReadSize - g_FileReadPos;
    if (size > 0x1000B4) {
        size = 0x1000B4;
    }
    while (PCread(s_PcFile, g_FileReadBuffer + g_FileReadPos, size) != size) {
        while (PClseek(s_PcFile, g_FileReadStart + g_FileReadPos, 0) !=
               g_FileReadStart + g_FileReadPos) {
        }
    }
    g_FileReadPos += size;
    if (g_FileReadPos < g_FileReadSize) {
        return 0;
    }
    return PcReadFinish();
}

// The share of the file read so far, in 256ths.
s32 FileReadProgress(void) {
    s32 value = (g_FileReadPos << 8) / g_FileReadSize;

    if (value > 256) {
        value = 256;
    }

    return value;
}

// Starts reading a whole file, into `buf` or a new allocation: from the CD
// when its name ends in ";1", otherwise from the host, prefixed with
// g_PcPathPrefix when set. Returns the buffer; FileReadPoll ends the read.
void* FileRead(u8* name, u8* buf, s32 size) {
    u8 path[PC_PATH_MAX];
    s32 i;

    if (name == NULL || (buf != NULL && size == 0)) {
        return NULL;
    }
    g_FileReadStart = 0;
    g_FileReadEnd = -1;
    for (i = 0; name[i] != 0; i++) {
    }
    if (i >= 2 && name[i - 1] == '1' && name[i - 2] == ';') {
        CdMusicStop();
        return CdFileReadByName(name, buf, size);
    }
    if (g_PcPathPrefix != NULL) {
        for (i = 0; i < PC_PATH_MAX && g_PcPathPrefix[i] != 0; i++) {
            path[i] = g_PcPathPrefix[i];
        }
        for (; i < PC_PATH_MAX && *name != 0; i++) {
            path[i] = *name++;
        }
        //! @bug A prefix and name of PC_PATH_MAX characters or more put the
        //! terminator past `path`, on the low byte of the caller's $s0, which
        //! the frame saves right after it. Only host names take this path.
        path[i] = 0;
        name = path;
    }
    return PcFileReadByName(name, buf, size);
}

// FileRead for entry `index` of the archive `name`, into a new allocation:
// offsets[0] is the entry count, offsets[index] and offsets[index + 1] the
// bounds of the entry in the file.
void* CddBlockRead(u8* name, s32* offsets, s32 index) {
    u8 path[PC_PATH_MAX];
    s32 i;

    if (name == NULL || index <= 0 || offsets[0] < index) {
        return NULL;
    }
    g_FileReadStart = offsets[index];
    g_FileReadEnd = offsets[index + 1];
    for (i = 0; name[i] != 0; i++) {
    }
    if (i >= 2 && name[i - 1] == '1' && name[i - 2] == ';') {
        CdMusicStop();
        return CdFileReadByName(name, NULL, 0);
    }
    if (g_PcPathPrefix != NULL) {
        for (i = 0; i < PC_PATH_MAX && g_PcPathPrefix[i] != 0; i++) {
            path[i] = g_PcPathPrefix[i];
        }
        for (; i < PC_PATH_MAX && *name != 0; i++) {
            path[i] = *name++;
        }
        //! @bug A prefix and name of PC_PATH_MAX characters or more put the
        //! terminator past `path`, on the low byte of the caller's $s0, which
        //! the frame saves right after it. Only host names take this path.
        path[i] = 0;
        name = path;
    }
    return PcFileReadByName(name, NULL, 0);
}

s32 FileReadPoll(void) {
    s32 result;

    if (!(g_FileReadFlags & FILE_READ_FROM_CD)) {
        result = PcReadPoll();
    } else {
        result = CdReadPoll();
    }
    return result;
}
