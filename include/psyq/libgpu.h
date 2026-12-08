// SPDX-License-Identifier: AGPL-3.0-or-later
// The public types follow sotn-decomp include/psxsdk/libgpu.h (AGPL-3.0);
// GpuEnv, GpuTable and GpuQue are ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/include/psyq_private.h (MIT, (c) 2026 Bash Alarmist).
// Both derive from Sony's PsyQ libraries.

#ifndef WILD9_PSYQ_LIBGPU_H
#define WILD9_PSYQ_LIBGPU_H

#include "types.h"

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
} DR_PRIO;

typedef struct {
    u32 tag;
    u32 code[2];
} DR_STP;

typedef struct {
    u32 tag;       /* 0x00 */
    u8 r0, g0, b0; /* 0x04 */
    u8 code;       /* 0x07 */
    s16 x0, y0;    /* 0x08 */
    s16 x1, y1;    /* 0x0C */
    s16 x2, y2;    /* 0x10 */
    s16 x3, y3;    /* 0x14 */
} POLY_F4;

typedef struct {
    u32 tag;       /* 0x00 */
    u8 r0, g0, b0; /* 0x04 */
    u8 code;       /* 0x07 */
    s16 x0, y0;    /* 0x08 */
    u8 r1, g1, b1; /* 0x0C */
    u8 pad1;       /* 0x0F */
    s16 x1, y1;    /* 0x10 */
    u8 r2, g2, b2; /* 0x14 */
    u8 pad2;       /* 0x17 */
    s16 x2, y2;    /* 0x18 */
    u8 r3, g3, b3; /* 0x1C */
    u8 pad3;       /* 0x1F */
    s16 x3, y3;    /* 0x20 */
} POLY_G4;

typedef struct {
    u32 tag;       /* 0x00 */
    u8 r0, g0, b0; /* 0x04 */
    u8 code;       /* 0x07 */
    s16 x0, y0;    /* 0x08 */
    s16 x1, y1;    /* 0x0C */
} LINE_F2;

typedef struct {
    u32 tag;       /* 0x00 */
    u8 r0, g0, b0; /* 0x04 */
    u8 code;       /* 0x07 */
    s16 x0, y0;    /* 0x08 */
    s16 x1, y1;    /* 0x0C */
    s16 x2, y2;    /* 0x10 */
    u32 pad;       /* 0x14 */
} LINE_F3;

typedef struct {
    u32 tag;       /* 0x00 */
    u8 r0, g0, b0; /* 0x04 */
    u8 code;       /* 0x07 */
    s16 x0, y0;    /* 0x08 */
    s16 x1, y1;    /* 0x0C */
    s16 x2, y2;    /* 0x10 */
    s16 x3, y3;    /* 0x14 */
    u32 pad;       /* 0x18 */
} LINE_F4;

typedef struct {
    u32 tag;     /* 0x00 */
    u32 code[1]; /* 0x04 */
} DR_TPAGE;

typedef struct {
    u32 tag;       /* 0x00 */
    u8 r0, g0, b0; /* 0x04 */
    u8 code;       /* 0x07 */
    s16 x0, y0;    /* 0x08 */
    u8 u0, v0;     /* 0x0C */
    u16 clut;      /* 0x0E */
    s16 w, h;      /* 0x10 */
} SPRT;

typedef struct {
    u32 tag;       /* 0x00 */
    u8 r0, g0, b0; /* 0x04 */
    u8 code;       /* 0x07 */
    s16 x0, y0;    /* 0x08 */
    u8 u0, v0;     /* 0x0C */
    u16 clut;      /* 0x0E */
    s16 x1, y1;    /* 0x10 */
    u8 u1, v1;     /* 0x14 */
    u16 tpage;     /* 0x16 */
    s16 x2, y2;    /* 0x18 */
    u8 u2, v2;     /* 0x1C */
    u16 pad1;      /* 0x1E */
    s16 x3, y3;    /* 0x20 */
    u8 u3, v3;     /* 0x24 */
    u16 pad2;      /* 0x26 */
} POLY_FT4;

typedef struct {
    u32 tag;       /* 0x00 */
    u8 r0, g0, b0; /* 0x04 */
    u8 code;       /* 0x07 */
    s16 x0, y0;    /* 0x08 */
    u8 u0, v0;     /* 0x0C */
    u16 clut;      /* 0x0E */
    u8 r1, g1, b1; /* 0x10 */
    u8 p1;         /* 0x13 */
    s16 x1, y1;    /* 0x14 */
    u8 u1, v1;     /* 0x18 */
    u16 tpage;     /* 0x1A */
    u8 r2, g2, b2; /* 0x1C */
    u8 p2;         /* 0x1F */
    s16 x2, y2;    /* 0x20 */
    u8 u2, v2;     /* 0x24 */
    u16 pad2;      /* 0x26 */
    u8 r3, g3, b3; /* 0x28 */
    u8 p3;         /* 0x2B */
    s16 x3, y3;    /* 0x2C */
    u8 u3, v3;     /* 0x30 */
    u16 pad3;      /* 0x32 */
} POLY_GT4;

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

// A queued GPU command: called with the queued parameter block and word.
typedef s32 (*GpuExec)(void* param, u32 arg);

// The low-level GPU entry points SYS.OBJ calls through.
typedef struct {
    char* ver;
    s32 (*addque)(GpuExec exec, void* param, u32 arg);
    s32 (*addque2)(GpuExec exec, void* param, s32 len, u32 arg);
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
    GpuExec func;
    void* p1;
    u32 p2;
    u32 buf[21];
} GpuQue;

// PsyQ's primitive tag accessors (libgpu.h): the length byte and the
// 24-bit link address of the tag.
#define getlen(p) (((P_TAG*)(p))->len)
#define setlen(p, _len) (((P_TAG*)(p))->len = (u8)(_len))
#define setaddr(p, _addr) (((P_TAG*)(p))->addr = (u32)(_addr))
// Sony writes 0xffffffff; the address is a 24 bit field, so the stored bits
// are the same and clang does not warn about the truncation.
#define termPrim(p) setaddr(p, 0xFFFFFF)

// PsyQ's primitive member setters (libgpu.h).
#define setcode(p, _code) (((P_TAG*)(p))->code = (u8)(_code))
#define setRGB0(p, _r0, _g0, _b0)                                              \
    ((p)->r0 = (_r0), (p)->g0 = (_g0), (p)->b0 = (_b0))
#define setXY4(p, _x0, _y0, _x1, _y1, _x2, _y2, _x3, _y3)                      \
    ((p)->x0 = (_x0), (p)->y0 = (_y0), (p)->x1 = (_x1), (p)->y1 = (_y1),       \
     (p)->x2 = (_x2), (p)->y2 = (_y2), (p)->x3 = (_x3), (p)->y3 = (_y3))

// PsyQ's draw mode command (libgpu.h `_get_mode`, `setDrawTPage`), for a
// DR_TPAGE: 0xE1 with the dither and draw-on-display bits and the page.
#define _get_mode(dfe, dtd, tpage)                                             \
    ((0xE1000000) | ((dtd) ? 0x0200 : 0) | ((dfe) ? 0x0400 : 0) |              \
     ((tpage) & 0x9FF))
#define setDrawTPage(p, dfe, dtd, tpage)                                       \
    setlen(p, 1), (p)->code[0] = _get_mode(dfe, dtd, tpage)

// PsyQ's texture page and CLUT ids (libgpu.h `getTPage`, `getClut`).
#define getTPage(tp, abr, x, y)                                                \
    ((((tp) & 0x3) << 7) | (((abr) & 0x3) << 5) | (((y) & 0x100) >> 4) |       \
     (((x) & 0x3FF) >> 6) | (((y) & 0x200) << 2))
#define getClut(x, y) (((y) << 6) | (((x) >> 4) & 0x3F))

// Sony's word view of a member and the one after it (LIBGPU's `LOW`): a
// RECT's x,y or w,h go to the GPU packed in one word.
#define LOW(x) (*(s32*)&(x))

#endif
