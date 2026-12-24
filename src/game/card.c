// SPDX-License-Identifier: AGPL-3.0-or-later
// The card module (CardInit to CardCheckFormat): see card.h.

#include "types.h"
#include "functions.h"
#include "card.h"
#include "psyq/libapi.h"

// What _card_status answers.
#define CARD_STATUS_IDLE 0x01
#define CARD_STATUS_TIMEOUT 0x11
#define CARD_STATUS_ERROR 0x21

// Bits of g_CardTransferFlags: the mode, the step of the mount (none: not
// started, or done), and whether the read is past the header.
#define TRANSFER_HEADER_READ 0x01
#define TRANSFER_READ 0x04
#define TRANSFER_WRITE 0x08
#define TRANSFER_MODE (TRANSFER_READ | TRANSFER_WRITE)
#define TRANSFER_CHECK 0x10
#define TRANSFER_CLEAR 0x20
#define TRANSFER_LOAD 0x40
#define TRANSFER_MOUNT (TRANSFER_CHECK | TRANSFER_CLEAR | TRANSFER_LOAD)

#define TRANSFER_TRIES 12

// One frame: the icon does not move.
#define CARD_ICON_FRAMES 1
#define CARD_FILE_TYPE (0x10 | CARD_ICON_FRAMES)
#define CARD_FILE_TYPE_FRAMES 0x03

static s32 s_CardTransferFd = -1;
static s32 s_CardTransferChannel = 0;

// The save's icon, a 9: its 16 colours, low byte first, and one frame of 16x16
// pixels at 4 bits, a row per line.
// clang-format off
static u8 s_CardIconClut[32] = {
    0x00, 0x00, 0x01, 0x80, 0x21, 0x80, 0x43, 0x80,
    0x85, 0x80, 0xA7, 0x80, 0xE9, 0x80, 0x2C, 0x81,
    0x6F, 0x81, 0xB1, 0x81, 0xD3, 0x81, 0x15, 0x82,
    0x79, 0x82, 0x9A, 0x82, 0xBC, 0x82, 0xFE, 0x82,
};

static CardSector s_CardIcon[CARD_ICON_FRAMES] = {{{
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x40, 0xEB, 0xFF, 0xFF, 0x9D, 0x02, 0x00,
    0x00, 0xE4, 0xEF, 0xFF, 0xFF, 0xFE, 0x2C, 0x10,
    0x00, 0xFB, 0x4E, 0x00, 0x00, 0xD4, 0x9F, 0x10,
    0x00, 0xFF, 0x09, 0x00, 0x00, 0x80, 0xEF, 0x10,
    0x00, 0xFF, 0x09, 0x00, 0x00, 0x90, 0xEF, 0x00,
    0x00, 0xFC, 0x4E, 0x00, 0x00, 0xE4, 0xFF, 0x00,
    0x00, 0xF5, 0xFF, 0xFF, 0xFF, 0xEF, 0xFF, 0x00,
    0x00, 0x50, 0xEC, 0xFF, 0xEF, 0x7B, 0xFF, 0x00,
    0x00, 0x00, 0x52, 0x55, 0x55, 0x82, 0xEF, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0xB0, 0xEF, 0x00,
    0x00, 0x50, 0x27, 0x00, 0x00, 0xD4, 0xAF, 0x00,
    0x00, 0xF5, 0xBF, 0x05, 0x40, 0xFB, 0x3E, 0x00,
    0x00, 0x90, 0xFF, 0xFF, 0xFF, 0xEF, 0x06, 0x00,
    0x00, 0x00, 0x84, 0x88, 0x88, 0x47, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
}}};
// clang-format on

// "Wild 9" in full-width Shift-JIS. Word aligned: the memcpy of CardWriteFile
// reads it with lw.
static CardTitle s_CardTitle __attribute__((aligned(4))) = {
    {0x7682, 0x8982, 0x8C82, 0x8482, 0x4081, 0x5882, 0}};

// Tentative definitions: commons in the ROM, though only this module uses them.

// Bytes of data in the whole transfer.
s32 g_CardTransferSize;
// Icon sectors left; -1 in a write past them.
s32 g_CardTransferIconSectors;
s32 g_CardTransferFlags;
// Bytes counted for the steps that move no data (CardTransferGetProgress).
s32 g_CardTransferOverhead;
s32 g_CardTransferResult;

// The events, in the order of CARD_OK to CARD_NEW: the driver's and the card
// file system's.
s32 g_CardHwEventEnd;
s32 g_CardHwEventError;
s32 g_CardHwEventTimeout;
s32 g_CardHwEventNew;
s32 g_CardSwEventEnd;
s32 g_CardSwEventError;
s32 g_CardSwEventTimeout;
s32 g_CardSwEventNew;

s32 g_CardTransferTries;
u8* g_CardTransferData;
s32 g_CardTransferDone;
char g_CardTransferName[64];
CardSectorBuffer g_CardTransferSector;

void CardInit(void) {
    EnterCriticalSection();
    g_CardSwEventEnd = OpenEvent(SwCARD, EvSpIOE, EvMdNOINTR, NULL);
    g_CardSwEventError = OpenEvent(SwCARD, EvSpERROR, EvMdNOINTR, NULL);
    g_CardSwEventTimeout = OpenEvent(SwCARD, EvSpTIMOUT, EvMdNOINTR, NULL);
    g_CardSwEventNew = OpenEvent(SwCARD, EvSpNEW, EvMdNOINTR, NULL);
    g_CardHwEventEnd = OpenEvent(HwCARD, EvSpIOE, EvMdNOINTR, NULL);
    g_CardHwEventError = OpenEvent(HwCARD, EvSpERROR, EvMdNOINTR, NULL);
    g_CardHwEventTimeout = OpenEvent(HwCARD, EvSpTIMOUT, EvMdNOINTR, NULL);
    g_CardHwEventNew = OpenEvent(HwCARD, EvSpNEW, EvMdNOINTR, NULL);
    ExitCriticalSection();
    InitCARD(0);
    StartCARD();
    _bu_init();
    EnableEvent(g_CardSwEventEnd);
    EnableEvent(g_CardSwEventError);
    EnableEvent(g_CardSwEventTimeout);
    EnableEvent(g_CardSwEventNew);
    EnableEvent(g_CardHwEventEnd);
    EnableEvent(g_CardHwEventError);
    EnableEvent(g_CardHwEventTimeout);
    EnableEvent(g_CardHwEventNew);
}

// Nothing calls it.
void CardShutdown(void) {
    EnterCriticalSection();
    CloseEvent(g_CardSwEventEnd);
    CloseEvent(g_CardSwEventError);
    CloseEvent(g_CardSwEventTimeout);
    CloseEvent(g_CardSwEventNew);
    CloseEvent(g_CardHwEventEnd);
    CloseEvent(g_CardHwEventError);
    CloseEvent(g_CardHwEventTimeout);
    CloseEvent(g_CardHwEventNew);
    ExitCriticalSection();
    StopCARD();
}

// Waits for the end of _card_info or _card_load.
s32 CardWaitSwEvent(void) {
    while (1) {
        if (TestEvent(g_CardSwEventEnd) == 1) {
            return CARD_OK;
        }
        if (TestEvent(g_CardSwEventError) == 1) {
            return CARD_ERROR;
        }
        if (TestEvent(g_CardSwEventTimeout) == 1) {
            return CARD_NONE;
        }
        if (TestEvent(g_CardSwEventNew) == 1) {
            return CARD_NEW;
        }
    }
}

// TestEvent also clears an event that fired.
void CardClearSwEvents(void) {
    TestEvent(g_CardSwEventEnd);
    TestEvent(g_CardSwEventError);
    TestEvent(g_CardSwEventTimeout);
    TestEvent(g_CardSwEventNew);
}

// Waits for the end of _card_clear or _card_read.
s32 CardWaitHwEvent(void) {
    while (1) {
        if (TestEvent(g_CardHwEventEnd) == 1) {
            return CARD_OK;
        }
        if (TestEvent(g_CardHwEventError) == 1) {
            return CARD_ERROR;
        }
        if (TestEvent(g_CardHwEventTimeout) == 1) {
            return CARD_NONE;
        }
        if (TestEvent(g_CardHwEventNew) == 1) {
            return CARD_NEW;
        }
    }
}

void CardClearHwEvents(void) {
    TestEvent(g_CardHwEventEnd);
    TestEvent(g_CardHwEventError);
    TestEvent(g_CardHwEventTimeout);
    TestEvent(g_CardHwEventNew);
}

s32 CardFormat(char* name) {
    char path[64];

    strcpy(path, name);
    return format(path);
}

// Asks whether a card is in, and whether it is new, and waits for the answer.
// Nothing calls it.
s32 CardCheck(s32 channel) {
    CardClearSwEvents();
    if (_card_info(channel)) {
        return CardWaitSwEvent();
    }
    return CARD_IDLE;
}

// Gets the card ready for the file functions: a new card has to be cleared
// first, and _card_load reads its directory.
s32 CardMount(s32 channel) {
    s32 result;

    CardClearSwEvents();
    if (_card_info(channel)) {
        result = CardWaitSwEvent();
    } else {
        result = CARD_IDLE;
    }
    if (result == CARD_NEW) {
        CardClearHwEvents();
        if (_card_clear(channel) == 1) {
            result = CardWaitHwEvent();
        } else {
            result = CARD_IDLE;
        }
    }
    if (result == CARD_OK) {
        CardClearSwEvents();
        _card_load(channel);
        result = CardWaitSwEvent();
        if (result == CARD_NEW) {
            result = CARD_UNFORMATTED;
        }
    }
    return result;
}

// Makes an empty file with room for `size` bytes after the header and the icon.
s32 CardCreateFile(char* name, s32 channel, u32 size) {
    char path[64];
    s32 result;
    s32 fd;

    strcpy(path, name);
    // The high halfword of the flags. `size` is reused: the ROM keeps both in
    // one register.
    size =
        ((size + CARD_SECTOR_SIZE * 2 + CARD_BLOCK_SIZE - 1) / CARD_BLOCK_SIZE)
        << 16;
    result = CardMount(channel);
    if (result == CARD_OK) {
        fd = open(path, size | FCREAT);
        if (fd != -1) {
            close(fd);
        } else {
            result = CARD_NO_FILE;
        }
    }
    return result;
}

// Writes a whole file, which must exist (CardCreateFile).
s32 CardWriteFile(char* name, s32 channel, void* src, s32 size) {
    CardSector buf;
    CardFileHeader header;
    char path[64];
    s32 result;
    s32 fd;
    s32 i;

    strcpy(path, name);
    memset(&header, 0, sizeof(header));
    header.magic[0] = 'S';
    header.magic[1] = 'C';
    header.type = CARD_FILE_TYPE;
    header.blocks =
        (size + sizeof(header) * 2 + CARD_BLOCK_SIZE - 1) / CARD_BLOCK_SIZE;
    // The module was built with the builtin memcpy, which inlines a constant
    // size copy (word moves: the stack and s_CardTitle are word aligned).
    __builtin_memcpy(&header.title, &s_CardTitle, sizeof(header.title));
    for (i = 0; i < 16; i++) {
        header.clut[i] =
            s_CardIconClut[i * 2] + (s_CardIconClut[i * 2 + 1] << 8);
    }
    result = CardMount(channel);
    if (result == CARD_OK) {
        fd = open(path, FWRITE);
        if (fd != -1) {
            result = write(fd, &header, sizeof(header));
            if (result != -1) {
                result = write(fd, s_CardIcon, sizeof(s_CardIcon));
                if (result != -1) {
                    for (; size > 0;
                         src = (u8*)src + sizeof(buf), size -= sizeof(buf)) {
                        memset(&buf, 0, sizeof(buf));
                        if (size < CARD_SECTOR_SIZE) {
                            memcpy(buf.data, src, size);
                        } else {
                            buf = *(CardSector*)src;
                        }
                        result = write(fd, &buf, sizeof(buf));
                        if (result == -1) {
                            break;
                        }
                    }
                }
            }
            close(fd);
            if (result == -1) {
                result = CARD_ERROR;
            } else {
                result = CARD_OK;
            }
        } else {
            result = CARD_NO_FILE;
        }
    }
    return result;
}

// Reads the first `size` bytes of a file, past the header and the icon.
//! @bug A sector that fails to read goes to `dst` all the same, from the buffer
//! just zeroed: a failed load wipes what the caller had there. The result of
//! the icon's read is not tested.
s32 CardReadFile(char* name, s32 channel, void* dst, s32 size) {
    CardSector buf;
    char path[64];
    s32 result;
    s32 fd;

    strcpy(path, name);
    result = CardMount(channel);
    if (result == CARD_OK) {
        fd = open(path, FREAD);
        if (fd != -1) {
            result = read(fd, &buf, sizeof(buf));
            if (result != -1) {
                read(fd, &buf, sizeof(buf));
                for (; size > 0;
                     size -= sizeof(buf), dst = (u8*)dst + sizeof(buf)) {
                    memset(&buf, 0, sizeof(buf));
                    result = read(fd, &buf, sizeof(buf));
                    if (size < CARD_SECTOR_SIZE) {
                        memcpy(dst, buf.data, size);
                    } else {
                        *(CardSector*)dst = buf;
                    }
                    if (result == -1) {
                        break;
                    }
                }
            }
            close(fd);
            if (result == -1) {
                result = CARD_ERROR;
            } else {
                result = CARD_OK;
            }
        } else {
            result = CARD_NO_FILE;
        }
    }
    return result;
}

// CardCheck without the wait: CardPollSwEvent gives the answer.
void CardCheckStart(s32 channel) {
    CardClearSwEvents();
    _card_info(channel);
}

// Tests the four events once; when none fired, the state of the driver on the
// channel of the transfer. ScriptOpMemoryCard polls with no transfer: its
// channel is 0, the initial one.
s32 CardPollSwEvent(void) {
    s32 status;

    if (TestEvent(g_CardSwEventEnd) == 1) {
        return CARD_OK;
    }
    if (TestEvent(g_CardSwEventError) == 1) {
        return CARD_ERROR;
    }
    if (TestEvent(g_CardSwEventTimeout) == 1) {
        return CARD_NONE;
    }
    if (TestEvent(g_CardSwEventNew) == 1) {
        return CARD_NEW;
    }
    status = _card_status(s_CardTransferChannel);
    if (status == CARD_STATUS_IDLE) {
        return CARD_IDLE;
    }
    if (status == CARD_STATUS_TIMEOUT) {
        _card_wait(s_CardTransferChannel);
        return CARD_NONE;
    }
    if (status == CARD_STATUS_ERROR) {
        _card_wait(s_CardTransferChannel);
        return CARD_ERROR;
    }
    return CARD_BUSY;
}

s32 CardPollHwEvent(void) {
    s32 status;

    if (TestEvent(g_CardHwEventEnd) == 1) {
        return CARD_OK;
    }
    if (TestEvent(g_CardHwEventError) == 1) {
        return CARD_ERROR;
    }
    if (TestEvent(g_CardHwEventTimeout) == 1) {
        return CARD_NONE;
    }
    if (TestEvent(g_CardHwEventNew) == 1) {
        return CARD_NEW;
    }
    status = _card_status(s_CardTransferChannel);
    if (status == CARD_STATUS_IDLE) {
        return CARD_IDLE;
    }
    if (status == CARD_STATUS_TIMEOUT) {
        _card_wait(s_CardTransferChannel);
        return CARD_NONE;
    }
    if (status == CARD_STATUS_ERROR) {
        _card_wait(s_CardTransferChannel);
        return CARD_ERROR;
    }
    return CARD_BUSY;
}

// CardMount for a transfer, a step per call. CARD_OK once the card is ready. A
// failure takes a try, and CardTransferStep goes on to the open all the same;
// with no try left, the last result.
s32 CardTransferMount(void) {
    s32 result;

    if (g_CardTransferTries <= 0) {
        return g_CardTransferResult;
    }
    result = CARD_BUSY;
    if (!(g_CardTransferFlags & TRANSFER_MOUNT)) {
        g_CardTransferOverhead = 0;
        CardClearSwEvents();
        _card_info(s_CardTransferChannel);
        g_CardTransferFlags |= TRANSFER_CHECK;
        return result;
    }
    if (g_CardTransferFlags & TRANSFER_CHECK) {
        g_CardTransferOverhead = CARD_SECTOR_SIZE;
        result = CardPollSwEvent();
        switch (result) {
        case CARD_NEW:
            CardClearHwEvents();
            if (_card_clear(s_CardTransferChannel) == 1) {
                g_CardTransferFlags =
                    (g_CardTransferFlags & ~TRANSFER_CHECK) | TRANSFER_CLEAR;
            } else {
                result = CARD_IDLE;
            }
            break;
        case CARD_OK:
            g_CardTransferFlags =
                (g_CardTransferFlags & ~TRANSFER_CHECK) | TRANSFER_LOAD;
            CardClearSwEvents();
            _card_load(s_CardTransferChannel);
            break;
        }
    }
    if (g_CardTransferFlags & TRANSFER_CLEAR) {
        g_CardTransferOverhead = CARD_SECTOR_SIZE * 2;
        result = CardPollHwEvent();
        if (result == CARD_OK) {
            g_CardTransferFlags =
                (g_CardTransferFlags & ~TRANSFER_CLEAR) | TRANSFER_LOAD;
            CardClearSwEvents();
            _card_load(s_CardTransferChannel);
        }
    }
    if (g_CardTransferFlags & TRANSFER_LOAD) {
        g_CardTransferOverhead = CARD_SECTOR_SIZE * 3;
        result = CardPollSwEvent();
        if (result == CARD_NEW) {
            result = CARD_UNFORMATTED;
        }
    }
    if (result != CARD_BUSY) {
        g_CardTransferFlags &= ~TRANSFER_MOUNT;
        if (result == CARD_OK) {
            return CARD_OK;
        }
        g_CardTransferResult = result;
        g_CardTransferTries--;
    }
    return CARD_BUSY;
}

void CardTransferClose(void) {
    close(s_CardTransferFd);
    s_CardTransferFd = -1;
    g_CardTransferFlags &= ~(TRANSFER_MOUNT | TRANSFER_HEADER_READ);
}

void CardTransferBuildHeader(void) {
    s32 i;

    memset(&g_CardTransferSector, 0, sizeof(g_CardTransferSector));
    g_CardTransferSector.header.magic[0] = 'S';
    g_CardTransferSector.header.magic[1] = 'C';
    g_CardTransferSector.header.type = CARD_FILE_TYPE;
    g_CardTransferSector.header.blocks =
        (g_CardTransferSize + sizeof(g_CardTransferSector) * 2 +
         CARD_BLOCK_SIZE - 1) /
        CARD_BLOCK_SIZE;
    g_CardTransferSector.header.title = s_CardTitle;
    for (i = 0; i < 16; i++) {
        g_CardTransferSector.header.clut[i] =
            s_CardIconClut[i * 2] + (s_CardIconClut[i * 2 + 1] << 8);
    }
}

// CARD_OK with the file open, CARD_BUSY to try again after another mount; with
// no try left, the last result.
s32 CardTransferOpen(void) {
    if (g_CardTransferTries <= 0) {
        return g_CardTransferResult;
    }
    g_CardTransferTries--;
    if ((g_CardTransferFlags & TRANSFER_MODE) == TRANSFER_READ) {
        s_CardTransferFd = open(g_CardTransferName, FASYNC | FREAD);
    } else if ((g_CardTransferFlags & TRANSFER_MODE) == TRANSFER_WRITE) {
        CardTransferBuildHeader();
        s_CardTransferFd = open(g_CardTransferName, FASYNC | FWRITE);
    } else {
        s_CardTransferFd = -1;
    }
    if (s_CardTransferFd == -1) {
        g_CardTransferResult = CARD_NO_FILE;
        return CARD_BUSY;
    }
    g_CardTransferIconSectors = CARD_ICON_FRAMES;
    g_CardTransferOverhead = CARD_SECTOR_SIZE * 4;
    g_CardTransferDone = 0;
    g_CardTransferFlags &= ~(TRANSFER_MOUNT | TRANSFER_HEADER_READ);
    return CARD_OK;
}

// Starts to read `size` bytes of a file, past the header and the icon, into
// `buf`; CardTransferStep does the rest. Nothing calls it, nor
// CardTransferStartWrite, CardTransferStep and CardTransferGetProgress.
s32 CardTransferStartRead(char* name, s32 channel, u8* buf, s32 size) {
    if (s_CardTransferFd != -1) {
        return CARD_NO_FILE;
    }
    strcpy(g_CardTransferName, name);
    g_CardTransferTries = TRANSFER_TRIES;
    g_CardTransferFlags = TRANSFER_READ;
    s_CardTransferChannel = channel;
    g_CardTransferSize = size;
    g_CardTransferData = buf;
    g_CardTransferDone = 0;
    g_CardTransferResult = CARD_IDLE;
    return CardTransferMount();
}

// Starts to write a whole file, which must exist.
s32 CardTransferStartWrite(char* name, s32 channel, u8* buf, s32 size) {
    if (s_CardTransferFd != -1) {
        return CARD_NO_FILE;
    }
    strcpy(g_CardTransferName, name);
    g_CardTransferTries = TRANSFER_TRIES;
    g_CardTransferFlags = TRANSFER_WRITE;
    s_CardTransferChannel = channel;
    g_CardTransferSize = size;
    g_CardTransferData = buf;
    g_CardTransferDone = 0;
    g_CardTransferResult = CARD_IDLE;
    return CardTransferMount();
}

// One step of the transfer: of the mount, the open, or a sector. The driver
// idle starts the next sector; its end of I/O event takes the one just read, or
// fills in the next one to write. CARD_BUSY until the end, CARD_OK then; with
// no try left, the error. CARD_IDLE when no transfer was started.
s32 CardTransferStep(void) {
    s32 mode = g_CardTransferFlags & TRANSFER_MODE;
    s32 result;
    s32 count;
    s32 i;

    if ((mode == TRANSFER_MODE) || (mode == 0)) {
        g_CardTransferResult = CARD_IDLE;
        return CARD_IDLE;
    }
    if (g_CardTransferFlags & TRANSFER_MOUNT) {
        result = CardTransferMount();
        if (result != CARD_OK) {
            return result;
        }
        return CARD_BUSY;
    }
    if (s_CardTransferFd == -1) {
        if (CardTransferOpen() != CARD_OK) {
            return CardTransferMount();
        }
        return CARD_BUSY;
    }
    result = CardPollSwEvent();
    switch (result) {
    case CARD_OK:
        if (mode == TRANSFER_READ) {
            if (!(g_CardTransferFlags & TRANSFER_HEADER_READ)) {
                g_CardTransferFlags |= TRANSFER_HEADER_READ;
                g_CardTransferIconSectors =
                    g_CardTransferSector.header.type & CARD_FILE_TYPE_FRAMES;
                g_CardTransferOverhead += CARD_SECTOR_SIZE;
            } else if (g_CardTransferIconSectors != 0) {
                g_CardTransferIconSectors--;
                g_CardTransferOverhead += CARD_SECTOR_SIZE;
            } else {
                count = g_CardTransferSize - g_CardTransferDone;
                if (count > CARD_SECTOR_SIZE) {
                    count = CARD_SECTOR_SIZE;
                }
                memcpy(g_CardTransferData + g_CardTransferDone,
                       g_CardTransferSector.block.data, count);
                g_CardTransferDone += count;
                if (g_CardTransferDone >= g_CardTransferSize) {
                    CardTransferClose();
                    g_CardTransferResult = CARD_OK;
                    return CARD_OK;
                }
            }
            memset(&g_CardTransferSector, 0, sizeof(g_CardTransferSector));
            lseek(s_CardTransferFd, CARD_SECTOR_SIZE, SEEK_CUR);
            break;
        }
        if (g_CardTransferIconSectors > 0) {
            g_CardTransferOverhead += CARD_SECTOR_SIZE;
            i = CARD_ICON_FRAMES - g_CardTransferIconSectors;
            g_CardTransferSector.block = s_CardIcon[i];
            g_CardTransferIconSectors--;
            break;
        }
        if (g_CardTransferIconSectors == 0) {
            g_CardTransferIconSectors = -1;
            g_CardTransferOverhead += CARD_SECTOR_SIZE;
        } else {
            g_CardTransferDone += CARD_SECTOR_SIZE;
        }
        if (g_CardTransferDone >= g_CardTransferSize) {
            CardTransferClose();
            g_CardTransferResult = CARD_OK;
            return CARD_OK;
        }
        count = g_CardTransferSize - g_CardTransferDone;
        if (count > CARD_SECTOR_SIZE) {
            count = CARD_SECTOR_SIZE;
        }
        //! @bug The sector is not cleared first: a short last one ends with
        //! bytes of the sector before it.
        memcpy(g_CardTransferSector.block.data,
               g_CardTransferData + g_CardTransferDone, count);
        break;
    case CARD_IDLE:
        if (mode == TRANSFER_READ) {
            result = read(s_CardTransferFd, &g_CardTransferSector,
                          sizeof(g_CardTransferSector));
        } else {
            result = write(s_CardTransferFd, &g_CardTransferSector,
                           sizeof(g_CardTransferSector));
        }
        if (result == -1) {
            CardTransferClose();
            g_CardTransferResult = CARD_IDLE;
        }
        break;
    case CARD_BUSY:
        break;
    case CARD_ERROR:
        g_CardTransferResult = result;
        CardTransferClose();
        return CardTransferMount();
    default:
        g_CardTransferResult = result;
        CardTransferClose();
        break;
    }
    return CARD_BUSY;
}

// How much of the transfer is done, 1 to 255.
//! @bug The icon's sectors go into the overhead and also leave the total, which
//! a write takes one below: it reaches 255 one sector early in a read, two in a
//! write.
s32 CardTransferGetProgress(void) {
    s32 scaled = (g_CardTransferDone + g_CardTransferOverhead) * 255;
    s32 total = g_CardTransferSize + CARD_SECTOR_SIZE * 5;
    s32 value = scaled / (total + g_CardTransferIconSectors * CARD_SECTOR_SIZE);

    if (value <= 0) {
        value = 1;
    }
    if (value >= 256) {
        value = 255;
    }
    return value;
}

// Lists the files of the device `name` ("bu00:") in `dir`; returns how many.
s32 CardListFiles(char* name, DIRENTRY* dir) {
    char path[128];
    s32 count;

    strcpy(path, name);
    strcat(path, "*");
    count = 0;
    if (firstfile(path, dir) == dir) {
        do {
            count++;
            dir++;
        } while (nextfile(dir) == dir);
    }
    return count;
}

// Reads the first sector of the card, which starts with "MC" when formatted.
s32 CardCheckFormat(s32 channel) {
    u8 buf[CARD_SECTOR_SIZE];
    s32 result;

    memset(buf, 0, sizeof(buf));
    CardClearHwEvents();
    _new_card();
    _card_read(channel, 0, buf);
    result = CardWaitHwEvent();
    if (result != CARD_OK) {
        return result;
    }
    if ((buf[0] != 'M') || (buf[1] != 'C')) {
        return CARD_UNFORMATTED;
    }
    return CARD_OK;
}
