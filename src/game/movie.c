// SPDX-License-Identifier: AGPL-3.0-or-later
// The movie module (MovieSliceCallback to MoviePlay): see movie.h.

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "movie.h"
#include "music.h"
#include "heap.h"
#include "sound.h"
#include "psyq/libcd.h"
#include "psyq/libspu.h"

#define SECTOR_SIZE 2048
#define RING_SECTORS 32
#define VLC_BUFFER_SIZE 0x28000
#define SLICE_BUFFER_SIZE 0x7800
// Halfwords DecDCTvlcBuild writes.
#define VLC_TABLE_COUNT 0x8800

// Polls before a wait gives up.
#define TIMEOUT 300000

static Movie s_Movies[MOVIE_COUNT] = {
    {"\\FLIC_CD.STR;1", 1, 1, 1, 589, 0, 40, 320, 240, 0},
    {"\\DMO1_CD.STR;1", 1, 1, 1, 491, 0, 0, 320, 240, -1},
    {"\\DMO2_CD.STR;1", 1, 1, 1, 490, 0, 0, 320, 240, -1},
    {"\\IPLOG_CD.STR;1", 1, 1, 1, 113, 0, 0, 320, 240, 75},
    {"\\TTS_CD.STR;1", 1, 1, 1, 121, 0, 0, 320, 240, 75},
    {"\\SLOGO_CD.STR;1", 1, 1, 1, 361, 0, 0, 320, 240, 75},
    {"\\CRED_CD.STR;1", 1, 1, 1, 2854, 0, 0, 320, 240, 0},
    {"\\BUT2_CD.STR;1", 1, 0, 1, 2913, 0, 0, 320, 240, 0},
};

// Tentative definition: a common in the ROM.
MoviePlayer* g_MoviePlayer;

// Starts decoding the next slice into the active slice buffer.
static inline void MovieDecodeSlice(void) {
    // Unused, but both callers have its 8 bytes in their frame: GCC 2.8.1
    // keeps an inlined function's locals. RECT is a guess: other small
    // aggregates match too.
    RECT rect;

    DecDCTout(
        g_MoviePlayer->imgBuf[g_MoviePlayer->imgId],
        (g_MoviePlayer->slice.w * ((g_MoviePlayer->slice.h + 15) & ~15)) >> 1);
}

// DecDCTout callback: sends the decoded slice to VRAM and starts the next one,
// or ends the frame and turns to the other rectangle.
void MovieSliceCallback(void) {
    RECT rect;
    s32 id;
    s32 remainder;

    // StCdInterrupt returns early, with the flag set, when a sector comes while
    // the MDEC writes a slice: it is run again here.
    if (g_MoviePlayer->isRgb24 && StCdIntrFlag) {
        StCdInterrupt();
        StCdIntrFlag = 0;
    }
    id = g_MoviePlayer->imgId;
    rect = g_MoviePlayer->slice;
    g_MoviePlayer->imgId ^= 1;
    if (g_MoviePlayer->isFirstSlice &&
        (remainder = g_MoviePlayer->rect[g_MoviePlayer->rectId].w %
                     g_MoviePlayer->slice.w) != 0) {
        g_MoviePlayer->isFirstSlice = 0;
        g_MoviePlayer->slice.x += remainder;
    } else {
        g_MoviePlayer->slice.x += g_MoviePlayer->slice.w;
    }
    if (g_MoviePlayer->slice.x <
        g_MoviePlayer->rect[g_MoviePlayer->rectId].x +
            g_MoviePlayer->rect[g_MoviePlayer->rectId].w) {
        MovieDecodeSlice();
    } else {
        g_MoviePlayer->isDone = 1;
        g_MoviePlayer->isFirstSlice = 1;
        g_MoviePlayer->rectId ^= 1;
        g_MoviePlayer->slice.x = g_MoviePlayer->rect[g_MoviePlayer->rectId].x;
        g_MoviePlayer->slice.y = g_MoviePlayer->rect[g_MoviePlayer->rectId].y;
    }
    LoadImage(&rect, g_MoviePlayer->imgBuf[id]);
}

// Waits until the frame is decoded; on a timeout it ends the frame itself.
void MovieWaitFrame(MoviePlayer* player) {
    s32 count = TIMEOUT;

    while (!player->isDone) {
        if (--count == 0) {
            player->isDone = 1;
            player->rectId ^= 1;
            player->slice.x = player->rect[player->rectId].x;
            player->slice.y = player->rect[player->rectId].y;
        }
    }
    player->isDone = 0;
}

// Returns the next frame of the stream, or NULL on a timeout. The size of the
// frame comes from its sector header.
u32* MovieNextFrame(MoviePlayer* player, Movie* movie) {
    u32* addr;
    StHEADER* sector;
    s32 count = TIMEOUT;

    while (StGetNext(&addr, &sector)) {
        if (--count == 0) {
            return NULL;
        }
    }
    if (sector->frameCount >= movie->endFrame) {
        // `player` is the same, but the ROM reloads the global.
        g_MoviePlayer->isOver = 1;
    }
    if (!movie->isRgb24) {
        player->rect[0].w = player->rect[1].w = sector->width;
    } else {
        player->rect[0].w = player->rect[1].w = sector->width * 3 / 2;
    }
    player->rect[0].h = player->rect[1].h = sector->height;
    player->slice.h = sector->height;
    return addr;
}

// Decompresses the next frame of the stream into the other VLC buffer.
//! @bug Each of the TIMEOUT tries is itself a wait of TIMEOUT polls: if the
//! stream stops before the end of the movie, the game in effect hangs here,
//! and the pad is not read.
void MovieDecodeVlc(MoviePlayer* player, Movie* movie) {
    u32* next;
    s32 count = TIMEOUT;

    while ((next = MovieNextFrame(player, movie)) == NULL) {
        if (--count == 0) {
            return;
        }
    }
    player->vlcId ^= 1;
    DecDCTvlc2(next, player->vlcBuf[player->vlcId], player->vlcTable);
    StFreeRing(next);
}

// Allocates the buffers and sets the two frame rectangles, one above the
// other in VRAM. Returns 0 when an allocation fails.
s32 MovieInitBuffers(MoviePlayer* player, Movie* movie) {
    s32 x;
    s32 y;

    if (movie->isRgb24) {
        player->slice.w = 24;
        x = movie->x * 3 / 2;
    } else {
        player->slice.w = 16;
        x = movie->x;
    }
    y = movie->y;
    if ((player->vlcBuf[0] = HeapAlloc(VLC_BUFFER_SIZE)) == NULL) {
        return 0;
    }
    if ((player->vlcBuf[1] = HeapAlloc(VLC_BUFFER_SIZE)) == NULL) {
        return 0;
    }
    player->vlcId = 0;
    if ((player->imgBuf[0] = HeapAlloc(SLICE_BUFFER_SIZE)) == NULL) {
        return 0;
    }
    if ((player->imgBuf[1] = HeapAlloc(SLICE_BUFFER_SIZE)) == NULL) {
        return 0;
    }
    player->imgId = 0;
    player->rectId = 0;
    player->isDone = 0;
    player->rect[0].x = x;
    player->rect[0].y = y;
    player->rect[1].x = x;
    player->rect[1].y = y + movie->height;
    player->isRgb24 = movie->isRgb24;
    player->slice.x = x;
    player->slice.y = y;
    return 1;
}

// Starts the stream of movie `index` and decompresses its first frame. Returns
// 0 on failure. Nothing frees what it allocates but the next HeapReset.
s32 MovieOpen(s32 index) {
    CdlFILE file;
    RECT rect;
    char name[32];
    s32 mode;
    Movie* movie;
    s32 i;

    if (index >= MOVIE_COUNT) {
        return 0;
    }
    if ((g_MoviePlayer = HeapAlloc(sizeof(*g_MoviePlayer))) == NULL) {
        return 0;
    }
    g_MoviePlayer->ring = NULL;
    g_MoviePlayer->vlcTable = NULL;
    g_MoviePlayer->vlcBuf[0] = NULL;
    g_MoviePlayer->vlcBuf[1] = NULL;
    g_MoviePlayer->imgBuf[0] = NULL;
    g_MoviePlayer->imgBuf[1] = NULL;
    if ((g_MoviePlayer->ring = HeapAlloc(RING_SECTORS * SECTOR_SIZE)) == NULL) {
        return 0;
    }
    if ((g_MoviePlayer->vlcTable = HeapAlloc(VLC_TABLE_COUNT * sizeof(u16))) ==
        NULL) {
        return 0;
    }
    DecDCTvlcBuild(g_MoviePlayer->vlcTable);
    movie = &s_Movies[index];
    g_MoviePlayer->index = index;
    g_MoviePlayer->isFirstSlice = 1;
    for (i = 0; i < 31 && movie->name[i] != '\0'; i++) {
        name[i] = movie->name[i];
    }
    name[i] = '\0';
    if (CdSearchFile(&file, name) == NULL) {
        return 0;
    }
    if (!MovieInitBuffers(g_MoviePlayer, movie)) {
        return 0;
    }
    DecDCTReset(0);
    DecDCToutCallback(MovieSliceCallback);
    StSetRing(g_MoviePlayer->ring, RING_SECTORS);
    StSetStream(movie->isRgb24, movie->startFrame, -1, NULL, NULL);
    mode = CdlModeStream | CdlModeRT;
    if (movie->isDoubleSpeed) {
        mode |= CdlModeSpeed;
    }
    while (CdControl(CdlSetmode, (u8*)&mode, NULL) == 0) {
    }
    VSync(3);
    while (CdControl(CdlSetloc, (u8*)&file.pos, NULL) == 0) {
    }
    VSync(3);
    while (CdRead2(mode) == 0) {
    }
    MovieDecodeVlc(g_MoviePlayer, movie);
    g_MoviePlayer->isOver = 0;
    rect.x = 0;
    rect.y = 0;
    rect.w = movie->width * 3 / 2;
    rect.h = movie->height * 2;
    ClearImage(&rect, 0, 0, (movie->isRgb24 ^ 1) << 6);
    g_MoviePlayer->skipDelay = movie->skipDelay;
    return 1;
}

// Decodes a frame and returns the display environment that shows it, or NULL
// once the movie is over or skipped.
DISPENV* MovieStep(void) {
    MoviePlayer* player;
    Movie* movie;
    s32 id;
    DISPENV* disp;

    if (g_MoviePlayer->isOver) {
        return NULL;
    }
    if (g_MoviePlayer->skipDelay > 0) {
        g_MoviePlayer->skipDelay--;
    } else {
        if (g_MoviePlayer->skipDelay < 0 && (D_8007C788[0].unk4 & 0xFFFF0000)) {
            return NULL;
        }
        if (D_8007C788[0].unk4 & (PRESSED_START | PRESSED_CROSS)) {
            return NULL;
        }
    }
    player = g_MoviePlayer;
    movie = &s_Movies[player->index];
    DecDCTin(player->vlcBuf[player->vlcId], movie->isRgb24);
    MovieDecodeSlice();
    MovieDecodeVlc(g_MoviePlayer, movie);
    MovieWaitFrame(g_MoviePlayer);
    id = g_MoviePlayer->rectId ^ 1;
    disp = &player->disp;
    //! @bug `x` is not scaled by 3 / 2 for 24 bit colour, as MovieInitBuffers
    //! does: the picture would be at x * 2 / 3. It is 0 in every movie.
    disp->disp.x = g_MoviePlayer->rect[id].x - movie->x;
    disp->disp.y = g_MoviePlayer->rect[id].y - movie->y;
    disp->disp.w = movie->width;
    disp->disp.h = movie->height;
    disp->screen.x = 0;
    disp->screen.y = 0;
    disp->screen.w = 256;
    disp->screen.h = 240;
    disp->isrgb24 = movie->isRgb24;
    disp->isinter = 0;
    disp->pad0 = 0;
    disp->pad1 = 0;
    return disp;
}

void MovieClose(void) {
    CdControl(CdlMute, NULL, NULL);
    DecDCToutCallback(NULL);
    StUnSetRing();
    CdControlB(CdlPause, NULL, NULL);
}

void MoviePlay(s32 index) {
    CdlATV vol;
    DISPENV* disp;
    s32 frame;

    CdControl(CdlMute, NULL, NULL);
    vol.val0 = 0xFF;
    vol.val1 = 0;
    vol.val2 = 0xFF;
    vol.val3 = 0;
    CdMix(&vol);
    SpuSetCommonCDMix(SPU_ON);
    SpuSetCommonCDVolume(0x1AE1, 0x1AE1);
    SetDispMask(0);
    func_8001D8DC(0, 0, 0);
    func_8001D8DC(1, 0, 0);
    CdMusicStop();
    SoundUnload();
    HeapReset();
    // The pads are read twice so that a button already held does not count as
    // just pressed, which can skip the movie.
    VSync(0);
    func_8001DF7C(0);
    func_8001DF7C(1);
    VSync(0);
    func_8001DF7C(0);
    func_8001DF7C(1);
    VSync(0);
    frame = 0;
    if (MovieOpen(index)) {
        while ((disp = MovieStep()) != NULL) {
            VSync(0);
            PutDispEnv(disp);
            SetDispMask(1);
            if (frame == 0) {
                CdControl(CdlDemute, NULL, NULL);
            }
            func_8001DF7C(0);
            func_8001DF7C(1);
            frame++;
        }
        MovieClose();
    }
    SetDispMask(0);
}
