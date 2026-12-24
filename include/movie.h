// SPDX-License-Identifier: AGPL-3.0-or-later

// The movie module (src/game/movie.c): the player of the .STR files on the
// disc. main calls MoviePlay, which returns when the movie ends, is skipped or
// does not open; nothing outside the module calls the rest.

#ifndef WILD9_MOVIE_H
#define WILD9_MOVIE_H

#include "types.h"
#include "psyq/libgpu.h"

// Indexes of s_Movies, named after the files. The disc has no file for DMO1,
// DMO2 and BUT2, and nothing plays them.
enum {
    MOVIE_FLIC = 0,
    MOVIE_DMO1 = 1,
    MOVIE_DMO2 = 2,
    MOVIE_IPLOG = 3,
    MOVIE_TTS = 4,
    MOVIE_SLOGO = 5,
    MOVIE_CRED = 6,
    MOVIE_BUT2 = 7,
    MOVIE_COUNT = 8
};

typedef struct {
    char* name;        /* 0x00 */
    s32 isRgb24;       /* 0x04 24 bit colour, else 16 */
    s32 isDoubleSpeed; /* 0x08 */
    s32 startFrame;    /* 0x0C */
    u32 endFrame;      /* 0x10 the first frame not shown */
    s32 x;             /* 0x14 of the picture on the screen */
    s32 y;             /* 0x18 */
    s32 width;         /* 0x1C of the screen */
    s32 height;        /* 0x20 */
    s32 skipDelay;     /* 0x24 frames before START or cross can skip it; -1, any
                          button can, at once */
} Movie;

// State of the movie being played. A frame goes from the disc to `ring`, then
// decompressed (VLC) to one of `vlcBuf`, and from there the MDEC decodes it in
// vertical slices, to `imgBuf` in turn, which MovieSliceCallback sends to one
// of the two rectangles of VRAM.
typedef struct {
    u32* vlcBuf[2];   /* 0x00 */
    s32 vlcId;        /* 0x08 */
    u32* imgBuf[2];   /* 0x0C */
    s32 imgId;        /* 0x14 */
    RECT rect[2];     /* 0x18 */
    s32 rectId;       /* 0x28 the one being decoded */
    RECT slice;       /* 0x2C */
    s32 isDone;       /* 0x34 the frame is decoded */
    s32 isRgb24;      /* 0x38 */
    u32* ring;        /* 0x3C */
    u16* vlcTable;    /* 0x40 */
    s32 isFirstSlice; /* 0x44 stays set if the slices fit the width */
    s32 isOver;       /* 0x48 */
    DISPENV disp;     /* 0x4C */
    s32 index;        /* 0x60 in s_Movies */
    s32 skipDelay;    /* 0x64 frames left */
} MoviePlayer;

void MovieSliceCallback(void);
void MovieWaitFrame(MoviePlayer* player);
u32* MovieNextFrame(MoviePlayer* player, Movie* movie);
void MovieDecodeVlc(MoviePlayer* player, Movie* movie);
s32 MovieInitBuffers(MoviePlayer* player, Movie* movie);
s32 MovieOpen(s32 index);
DISPENV* MovieStep(void);
void MovieClose(void);
void MoviePlay(s32 index);

#endif
