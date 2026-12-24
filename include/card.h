// SPDX-License-Identifier: AGPL-3.0-or-later

// The card module (src/game/card.c): the memory card. CardMount,
// CardCheckFormat and the file functions (CardCreateFile, CardReadFile,
// CardWriteFile) wait for the card. The CardTransfer functions do the same work
// one step per call, but nothing starts a transfer. main calls CardInit;
// ScriptOpMemoryCard (script.c) is the only other user.

#ifndef WILD9_CARD_H
#define WILD9_CARD_H

#include "types.h"
#include "psyq/libapi.h"

#define CARD_SECTOR_SIZE 128
#define CARD_BLOCK_SIZE 0x2000
// Blocks for files on a card.
#define CARD_BLOCKS 15

// Results of the card functions, except CardFormat, which returns format's. The
// first four are also the events, in the order CardInit opens them.
enum {
    CARD_OK = 0,
    CARD_ERROR = 1,
    CARD_NONE = 2,
    // A card put in since the last access.
    CARD_NEW = 3,
    CARD_UNFORMATTED = 4,
    // The file does not open. From CardTransferStartRead and
    // CardTransferStartWrite: another transfer has its file open.
    CARD_NO_FILE = 5,
    // The driver has nothing to do, or refused the command.
    CARD_IDLE = 6,
    CARD_BUSY = 7
};

// Title in the header of a save file. CardTransferBuildHeader copies it with
// lwl/lwr and a final lh/sh, so its members are halfwords.
typedef struct {
    u16 chars[7]; /* 0x00 */
} CardTitle;

// First sector of a save file, in the format of the console's card manager.
typedef struct {
    char magic[2];   /* 0x00 "SC" */
    u8 type;         /* 0x02 0x10 and the number of icon frames */
    u8 blocks;       /* 0x03 */
    CardTitle title; /* 0x04 Shift-JIS */
    u8 pad12[0x4E];  /* 0x12 */
    u16 clut[16];    /* 0x60 of the icon */
} CardFileHeader;

// A struct so that a sector is copied by assignment, as in the ROM:
// CardReadFile and CardWriteFile test the alignment of the caller's buffer and
// move 16 bytes per step.
typedef struct {
    u8 data[CARD_SECTOR_SIZE]; /* 0x00 */
} CardSector;

typedef union {
    CardFileHeader header; /* 0x00 */
    CardSector block;      /* 0x00 */
} CardSectorBuffer;

void CardInit(void);
void CardShutdown(void);
s32 CardWaitSwEvent(void);
void CardClearSwEvents(void);
s32 CardWaitHwEvent(void);
void CardClearHwEvents(void);
s32 CardFormat(char* name);
s32 CardCheck(s32 channel);
s32 CardMount(s32 channel);
s32 CardCreateFile(char* name, s32 channel, u32 size);
s32 CardWriteFile(char* name, s32 channel, void* src, s32 size);
s32 CardReadFile(char* name, s32 channel, void* dst, s32 size);
void CardCheckStart(s32 channel);
s32 CardPollSwEvent(void);
s32 CardPollHwEvent(void);
s32 CardTransferMount(void);
void CardTransferClose(void);
void CardTransferBuildHeader(void);
s32 CardTransferOpen(void);
s32 CardTransferStartRead(char* name, s32 channel, u8* buf, s32 size);
s32 CardTransferStartWrite(char* name, s32 channel, u8* buf, s32 size);
s32 CardTransferStep(void);
s32 CardTransferGetProgress(void);
s32 CardListFiles(char* name, DIRENTRY* dir);
s32 CardCheckFormat(s32 channel);

#endif
