// SPDX-License-Identifier: AGPL-3.0-or-later
// The public types follow sotn-decomp include/psxsdk/libgpu.h (AGPL-3.0);
// GpuEnv, GpuTable and GpuQue are ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/include/psyq_private.h (MIT, (c) 2026 Bash Alarmist).
// Both derive from Sony's PsyQ libraries.

#ifndef WILD9_PSYQ_LIBGPU_H
#define WILD9_PSYQ_LIBGPU_H

#include "types.h"

// The header word every primitive starts with.
typedef struct {
    u32 addr : 24;
    u32 len : 8;
    u8 r0, g0, b0, code;
} P_TAG;

typedef struct {
    s16 x; /* 0x0 */
    s16 y; /* 0x2 */
    s16 w; /* 0x4 */
    s16 h; /* 0x6 */
} RECT;

// A drawing environment packed as a primitive.
typedef struct {
    u32 tag;      /* 0x00 */
    u32 code[15]; /* 0x04 */
} DR_ENV;

typedef struct {
    u32 tag;
    u32 code[2];
} DR_AREA;

typedef struct {
    u32 tag;
    u32 code[2];
} DR_OFFSET;

typedef struct {
    u32 tag;
    u32 code[2];
} DR_MODE;

typedef struct {
    u32 tag;
    u32 code[2];
} DR_TWIN;

typedef struct {
    u32 tag;
    u32 code[5];
} DR_MOVE;

typedef struct {
    u32 tag;
    u32 code[2];
} DR_STP;

typedef struct {
    RECT clip;     /* 0x00 */
    s16 ofs[2];    /* 0x08 */
    RECT tw;       /* 0x0C texture window */
    u16 tpage;     /* 0x14 */
    u8 dtd;        /* 0x16 dither */
    u8 dfe;        /* 0x17 draw on the displayed area */
    u8 isbg;       /* 0x18 clear the background */
    u8 r0, g0, b0; /* 0x19 */
    DR_ENV dr_env; /* 0x1C */
} DRAWENV;

typedef struct {
    RECT disp;   /* 0x00 */
    RECT screen; /* 0x08 */
    u8 isinter;  /* 0x10 */
    u8 isrgb24;  /* 0x11 */
    u8 pad0;     /* 0x12 */
    u8 pad1;     /* 0x13 */
} DISPENV;

// libgpu SYS.OBJ state.
typedef struct {
    u8 type;                 /* 0x00 */
    u8 queue;                /* 0x01 */
    u8 level;                /* 0x02 debug level */
    u8 reverse;              /* 0x03 */
    s16 w;                   /* 0x04 */
    s16 h;                   /* 0x06 */
    volatile s32 cb_pending; /* 0x08 */
    void (*drawsync)(void);  /* 0x0C */
    DRAWENV draw;            /* 0x10 */
    DISPENV disp;            /* 0x6C */
} GpuEnv;

// The low-level GPU entry points SYS.OBJ calls through.
typedef struct {
    char* ver;
    s32 (*addque)(s32 (*exec)(u32 p1, u32 p2), u32 p1, u32 p2);
    s32 (*addque2)(s32 (*exec)(u32 p1, u32 p2), u32 p1, s32 len, u32 p2);
    s32 (*clr)(RECT* rect, u32 color);
    s32 (*ctl)(u32 word);
    s32 (*cwb)(u32* data, s32 n);
    void (*cwc)(u32* p);
    s32 (*drs)(RECT* rect, u32* p);
    s32 (*dws)(RECT* rect, u32* p);
    s32 (*exeque)(void);
    s32 (*getctl)(s32 n);
    s32 (*otc)(u32* ot, s32 n);
    s32 (*param)(s32 x);
    s32 (*reset)(s32 mode);
    u32 (*status)(void);
    s32 (*sync)(s32 mode);
} GpuTable;

// One entry of the command queue.
typedef struct {
    s32 (*func)(u32 p1, u32 p2);
    u32 p1;
    u32 p2;
    u32 buf[21];
} GpuQue;

#endif
