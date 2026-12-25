// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBGPU SYS.OBJ.
// The functions: Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_1.c to libgpu_sys_6.c (MIT, (c) 2026 Bash
// Alarmist), but SetTexWindow, SetPriority and SetDrawMode: Ported from
// psy-q-decomp src/gpu/sys.c (MIT, (c) 2024 the psy-q-decomp contributors), and
// SetDrawStp, get_mode, LIMIT and parts of SetDrawEnv and SetDrawEnv2: Ported
// from dcb_decomp src/main/psyq/libgpu_p33.c and libgpu_sys_2.c (MIT, (c) 2026
// ReGame Labs). The data, but s_OtEndCopy, s_DispHRanges and s_DispDotClocks,
// and the names of the static functions: Ported from psy-q-decomp
// src/gpu/sys.c, where memsetGpu is memset. All derive from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"

#define LIMIT(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))

// DMA channel control: a transfer is running.
#define DMA_BUSY 0x01000000

// GPU status, read from GP1: ready for a command, and to send pixels.
#define GPU_READY_CMD 0x04000000
#define GPU_READY_READ 0x08000000

static void checkRECT(const char* log, RECT* r);
static void SetDrawEnv2(DR_ENV* dr_env, DRAWENV* env);
static u32 get_mode(s32 dfe, s32 dtd, s32 tpage);
static u32 get_cs(s16 x, s16 y);
static u32 get_ce(s16 x, s16 y);
static u32 get_ofs(s16 x, s16 y);
static u32 get_tw(RECT* rect);
static u32 _status(void);
static s32 _otc(u32* ot, s32 n);
static s32 _clr(RECT* rect, u32 color);
static s32 _dws(RECT* rect, u32* data);
static s32 _drs(RECT* rect, u32* data);
static void _ctl(u32 command);
static s32 _getctl(s32 n);
static s32 _cwb(u32* data, s32 n);
static void _cwc(u32* p);
static s32 _param(s32 n);
static s32 _addque(GpuExec func, void* p1, u32 p2);
static s32 _addque2(GpuExec func, void* p1, s32 len, u32 p2);
static s32 _exeque(void);
static inline s32 _reset(s32 mode);
static s32 _sync(s32 mode);
static inline void set_alarm(void);
static s32 get_alarm(void);
static s32 _version(s32 mode);
static void memsetGpu(void* ptr, s32 value, s32 num);

// The version record of the library ("Ps", library 0x07, 4.2), which nothing
// reads: __ps_libinfo__ in psy-q-decomp.
static s32 D_80075428[2] = {0x21077350, 0x004238AD};

static GpuTable s_GpuTable = {
    "$Id: sys.c,v 1.140 1998/01/12 07:52:27 noda Exp $",
    _addque,
    _addque2,
    _clr,
    (s32 (*)(u32))_ctl, // As a void member, PutDispEnv does not match.
    _cwb,
    _cwc,
    _drs,
    _dws,
    _exeque,
    _getctl,
    _otc,
    _param,
    _reset,
    _status,
    _sync,
};
static GpuTable* s_GpuTablePtr = &s_GpuTable;
// GPU_printf, GEnv, _qin and _qout are not static: PsyQ 4.5 exports them.
s32 (*GPU_printf)(const char* fmt, ...) = printf;
GpuEnv GEnv = {0};
// The size of the frame buffer, by GEnv.type.
static s32 s_GpuWidths[] = {1024, 1024, 1024};
static s32 s_GpuHeights[] = {512, 512, 1024};
// Copies a rectangle inside the frame buffer (GP0 0x80): source, destination
// and size are filled in.
static u32 s_MoveImagePrim[5] = {0x04FFFFFF, 0x80000000};
// What ends a cleared ordering table: a copy of 2 by 1 pixels onto themselves,
// then an empty packet.
static u32 s_OtEndNop[5] = {0x04FFFFFF};
static u32 s_OtEndCopy[5] = {0, 0x80000000, 0, 0, 0x00010002};
// By video mode (NTSC, PAL) and width (up to 280, 352, 400, 560 and above): the
// first and last GPU clock of a line, and the GPU clocks of a pixel.
static u16 s_DispHRanges[2][5][2] = {
    {{590, 3150}, {600, 3160}, {539, 3227}, {615, 3175}, {620, 3180}},
    {{610, 3170}, {624, 3184}, {560, 3248}, {635, 3195}, {640, 3200}},
};
static u8 s_DispDotClocks[] = {10, 8, 7, 5, 4};
// GP0 and GP1, DMA channel 2 (GPU), channel 6 (ordering table clear) and the
// DMA control register.
static volatile u32* s_Gp0 = (volatile u32*)0x1F801810;
static volatile u32* s_Gp1 = (volatile u32*)0x1F801814;
static volatile u32** s_GpuDmaMadr = (volatile u32**)0x1F8010A0;
static volatile u32* s_GpuDmaBcr = (volatile u32*)0x1F8010A4;
static volatile u32* s_GpuDmaChcr = (volatile u32*)0x1F8010A8;
static volatile u32** s_OtcMadr = (volatile u32**)0x1F8010E0;
static volatile u32* s_OtcBcr = (volatile u32*)0x1F8010E4;
static volatile u32* s_OtcChcr = (volatile u32*)0x1F8010E8;
static volatile u32* s_GpuDmaControl = (volatile u32*)0x1F8010F0;
volatile s32 _qin = 0;
volatile s32 _qout = 0;
static s32 s_AddqueMask = 0;
static s32 s_ExequeMask = 0;
static s32 s_ResetMask = 0;
// The timeout: a VSync count, and the calls of get_alarm since set_alarm.
static s32 s_AlarmTime = 0;
static s32 s_AlarmPolls = 0;

// What _clr sends: the fill, and after it the drawing area and offset it
// changed.
static u32 s_ClearPrim[9];
static u32 s_ClearRestorePrim[8];
// The low byte of the last word _ctl sent with each GP1 command.
static u8 s_GpuCtlBytes[0x100];

// Not static: the PsyQ signatures list it as an external symbol.
volatile GpuQue _que[64];

//! @bug _reset gives the GPU type for mode 0 only, so modes 3 and 5 leave
//! GEnv.type 0 on any GPU. The game only uses mode 0.
s32 ResetGraph(s32 mode) {
    switch (mode & 7) {
    case 0:
    case 3:
        printf("ResetGraph:jtb=%08x,env=%08x\n", &s_GpuTable, &GEnv);
    case 5:
        memsetGpu(&GEnv, 0, sizeof(GEnv));
        ResetCallback();
        GPU_cw((u32)s_GpuTablePtr & 0xFFFFFF);
        GEnv.type = _reset(mode);
        GEnv.queue = 1;
        GEnv.w = s_GpuWidths[GEnv.type];
        GEnv.h = s_GpuHeights[GEnv.type];
        memsetGpu(&GEnv.draw, -1, sizeof(DRAWENV));
        memsetGpu(&GEnv.disp, -1, sizeof(DISPENV));
        return GEnv.type;
    }
    if (GEnv.level >= 2) {
        GPU_printf("ResetGraph(%d)...\n", mode);
    }
    return s_GpuTablePtr->reset(1);
}

s32 SetGraphDebug(s32 level) {
    u8 prev = GEnv.level;

    GEnv.level = level;
    if (GEnv.level) {
        GPU_printf("SetGraphDebug:level:%d,type:%d reverse:%d\n", GEnv.level,
                   GEnv.type, GEnv.reverse);
    }
    return prev;
}

s32 SetGraphQueue(s32 mode) {
    u8 prev = GEnv.queue;

    if (GEnv.level >= 2) {
        GPU_printf("SetGrapQue(%d)...\n", mode);
    }
    if (mode != GEnv.queue) {
        s_GpuTablePtr->reset(1);
        GEnv.queue = mode;
        DMACallback(2, NULL);
    }
    return prev;
}

s32 GetGraphDebug(void) { return GEnv.level; }

u32 DrawSyncCallback(void (*func)(void)) {
    void (*prev)(void);

    if (GEnv.level >= 2) {
        GPU_printf("DrawSyncCallback(%08x)...\n", func);
    }
    prev = GEnv.drawsync;
    GEnv.drawsync = func;
    return (u32)prev;
}

// Turning the display off also forgets the display environment, so the next
// PutDispEnv sends all of it.
void SetDispMask(s32 mask) {
    if (GEnv.level >= 2) {
        GPU_printf("SetDispMask(%d)...\n", mask);
    }
    if (!mask) {
        memsetGpu(&GEnv.disp, -1, sizeof(DISPENV));
    }
    s_GpuTablePtr->ctl(mask ? 0x03000000 : 0x03000001);
}

s32 DrawSync(s32 mode) {
    if (GEnv.level >= 2) {
        GPU_printf("DrawSync(%d)...\n", mode);
    }
    return s_GpuTablePtr->sync(mode);
}

// Reports a rectangle outside the frame buffer at debug level 1 and every one
// at level 2.
static void checkRECT(const char* log, RECT* r) {
    switch (GEnv.level) {
    case 1:
        if ((r->w > GEnv.w) || (r->w + r->x > GEnv.w) || (r->y > GEnv.h) ||
            (r->y + r->h > GEnv.h) || (r->w <= 0) || (r->x < 0) || (r->y < 0) ||
            (r->h <= 0)) {
            GPU_printf("%s:bad RECT", log);
            GPU_printf("(%d,%d)-(%d,%d)\n", r->x, r->y, r->w, r->h);
        }
        break;
    case 2:
        GPU_printf("%s:", log);
        GPU_printf("(%d,%d)-(%d,%d)\n", r->x, r->y, r->w, r->h);
        break;
    }
}

s32 ClearImage(RECT* rect, u8 r, u8 g, u8 b) {
    checkRECT("ClearImage", rect);
    return s_GpuTablePtr->addque2((GpuExec)s_GpuTablePtr->clr, rect,
                                  sizeof(RECT), (b << 16) | (g << 8) | r);
}

// As ClearImage, but may draw on the displayed area.
s32 ClearImage2(RECT* rect, u8 r, u8 g, u8 b) {
    checkRECT("ClearImage2", rect);
    return s_GpuTablePtr->addque2(
        (GpuExec)s_GpuTablePtr->clr, rect, sizeof(RECT),
        0x80000000 | (b << 16) | (g << 8) | r);
}

s32 LoadImage(RECT* rect, u32* p) {
    checkRECT("LoadImage", rect);
    return s_GpuTablePtr->addque2(
        (GpuExec)s_GpuTablePtr->dws, rect, sizeof(RECT), (u32)p);
}

s32 StoreImage(RECT* rect, u32* p) {
    checkRECT("StoreImage", rect);
    return s_GpuTablePtr->addque2(
        (GpuExec)s_GpuTablePtr->drs, rect, sizeof(RECT), (u32)p);
}

s32 MoveImage(RECT* rect, s32 x, s32 y) {
    checkRECT("MoveImage", rect);
    if ((rect->w == 0) || (rect->h == 0)) {
        return -1;
    }
    s_MoveImagePrim[2] = LOW(rect->x);
    s_MoveImagePrim[3] = (y << 16) | (x & 0xFFFF);
    s_MoveImagePrim[4] = LOW(rect->w);
    return s_GpuTablePtr->addque2((GpuExec)s_GpuTablePtr->cwc, s_MoveImagePrim,
                                  sizeof(s_MoveImagePrim), 0);
}

u32* ClearOTag(u32* ot, s32 n) {
    if (GEnv.level >= 2) {
        GPU_printf("ClearOTag(%08x,%d)...\n", ot, n);
    }
    while (--n) {
        setlen(ot, 0);
        setaddr(ot, ot + 1);
        ot++;
    }
    s_OtEndCopy[0] = ((u32)s_OtEndNop & 0xFFFFFF) | 0x04000000;
    *ot = (u32)s_OtEndCopy & 0xFFFFFF;
    return ot;
}

u32* ClearOTagR(u32* ot, s32 n) {
    if (GEnv.level >= 2) {
        GPU_printf("ClearOTagR(%08x,%d)...\n", ot, n);
    }
    s_GpuTablePtr->otc(ot, n);
    s_OtEndCopy[0] = ((u32)s_OtEndNop & 0xFFFFFF) | 0x04000000;
    *ot = (u32)s_OtEndCopy & 0xFFFFFF;
    return ot;
}

void DrawPrim(void* p) {
    s32 len = getlen(p);

    s_GpuTablePtr->sync(0);
    s_GpuTablePtr->cwb((u32*)&((P_TAG*)p)->r0, len);
}

void DrawOTag(u32* p) {
    if (GEnv.level >= 2) {
        GPU_printf("DrawOTag(%08x)...\n", p);
    }
    s_GpuTablePtr->addque2((GpuExec)s_GpuTablePtr->cwc, p, 0, 0);
}

DRAWENV* PutDrawEnv(DRAWENV* env) {
    if (GEnv.level >= 2) {
        GPU_printf("PutDrawEnv(%08x)...\n", env);
    }
    SetDrawEnv2(&env->dr_env, env);
    termPrim(&env->dr_env);
    s_GpuTablePtr->addque2(
        (GpuExec)s_GpuTablePtr->cwc, &env->dr_env, sizeof(DR_ENV), 0);
    memcpy(&GEnv.draw, env, sizeof(DRAWENV));
    return env;
}

//! @bug The debug message has `&` where the second `%` should be, so it never
//! shows `env`.
void DrawOTagEnv(u32* p, DRAWENV* env) {
    if (GEnv.level >= 2) {
        GPU_printf("DrawOTagEnv(%08x,&08x)...\n", p, env);
    }
    SetDrawEnv2(&env->dr_env, env);
    setaddr(&env->dr_env, p);
    s_GpuTablePtr->addque2(
        (GpuExec)s_GpuTablePtr->cwc, &env->dr_env, sizeof(DR_ENV), 0);
    memcpy(&GEnv.draw, env, sizeof(DRAWENV));
}

DRAWENV* GetDrawEnv(DRAWENV* env) {
    memcpy(env, &GEnv.draw, sizeof(DRAWENV));
    return env;
}

DISPENV* PutDispEnv(DISPENV* env) {
    s32 hStart;
    s32 vStart;
    s32 mode = 0x08000000;
    s32 vEnd;
    s32 hEnd;
    s32 clk;
    s32 len;
    // `volatile` keeps the four halfword loads of each comparison.
    volatile RECT* r;

    if (GEnv.level >= 2) {
        GPU_printf("PutDispEnv(%08x)...\n", env);
    }
    s_GpuTablePtr->ctl(
        0x05000000 | ((env->disp.y & 0x3FF) << 10) | (env->disp.x & 0x3FF));
    r = &GEnv.disp.disp;
    if ((LOW(GEnv.disp.isinter) != LOW(env->isinter)) ||
        (r->x != env->disp.x) || (r->y != env->disp.y) ||
        (r->w != env->disp.w) || (r->h != env->disp.h)) {
        env->pad0 = GetVideoMode();
        if (env->pad0 == 1) {
            mode |= 8;
        }
        if (env->isrgb24) {
            mode |= 0x10;
        }
        if (env->isinter) {
            mode |= 0x20;
        }
        if (GEnv.reverse) {
            mode |= 0x80;
        }
        if (env->disp.w > 280) {
            if (env->disp.w <= 352) {
                mode |= 1;
            } else if (env->disp.w <= 400) {
                mode |= 0x40;
            } else if (env->disp.w <= 560) {
                mode |= 2;
            } else {
                mode |= 3;
            }
        }
        // Testing `>` does not match.
        if (env->disp.h <= (env->pad0 ? 288 : 256)) {
        } else {
            mode |= 0x24;
        }
        s_GpuTablePtr->ctl(mode);
        env->pad0 = 8;
    }
    r = &GEnv.disp.screen;
    if ((r->x != env->screen.x) || (r->y != env->screen.y) ||
        (r->w != env->screen.w) || (r->h != env->screen.h) ||
        (env->pad0 == 8)) {
        env->pad0 = GetVideoMode();
        vStart = env->screen.y + (env->pad0 ? 19 : 16);
        vEnd = vStart + (env->screen.h ? env->screen.h : 240);
        if (env->disp.w <= 280) {
            clk = 0;
        } else if (env->disp.w <= 352) {
            clk = 1;
        } else if (env->disp.w <= 400) {
            clk = 2;
        } else if (env->disp.w <= 560) {
            clk = 3;
        } else {
            clk = 4;
        }
        hStart = s_DispHRanges[env->pad0][clk][0] +
                 env->screen.x * s_DispDotClocks[clk];
        len =
            s_DispHRanges[env->pad0][clk][1] - s_DispHRanges[env->pad0][clk][0];
        hEnd = hStart + (env->screen.w ? (len * env->screen.w) >> 8 : len);
        if (env->pad0) {
            hStart = LIMIT(hStart, 540, 3220);
            hEnd = LIMIT(hEnd, hStart + s_DispDotClocks[clk] * 4, 3260);
            vStart = LIMIT(vStart, 19, 303);
            vEnd = LIMIT(vEnd, vStart + 2, 305);
        } else {
            hStart = LIMIT(hStart, 500, 3250);
            hEnd = LIMIT(hEnd, hStart + s_DispDotClocks[clk] * 4, 3290);
            vStart = LIMIT(vStart, 16, 257);
            vEnd = LIMIT(vEnd, vStart + 2, 258);
        }
        s_GpuTablePtr->ctl(
            0x06000000 | ((hEnd & 0xFFF) << 12) | (hStart & 0xFFF));
        s_GpuTablePtr->ctl(
            0x07000000 | ((vEnd & 0x3FF) << 10) | (vStart & 0x3FF));
    }
    memcpy(&GEnv.disp, env, sizeof(DISPENV));
    return env;
}

DISPENV* GetDispEnv(DISPENV* env) {
    memcpy(env, &GEnv.disp, sizeof(DISPENV));
    return env;
}

u32 GetODE(void) { return s_GpuTablePtr->status() >> 31; }

void SetTexWindow(DR_TWIN* p, RECT* tw) {
    setlen(p, 2);
    p->code[0] = get_tw(tw);
    p->code[1] = 0;
}

void SetDrawArea(DR_AREA* p, RECT* r) {
    setlen(p, 2);
    p->code[0] = get_cs(r->x, r->y);
    p->code[1] = get_ce(r->x + r->w - 1, r->y + r->h - 1);
}

void SetDrawOffset(DR_OFFSET* p, u16* ofs) {
    setlen(p, 2);
    p->code[0] = get_ofs(ofs[0], ofs[1]);
    p->code[1] = 0;
}

// Builds a mask bit setting primitive (GPU command 0xE6): `pbc` sets bit 1
// (skip pixels whose mask bit is set), `pbw` bit 0 (set it on drawn pixels).
void SetPriority(DR_PRIO* p, s32 pbc, s32 pbw) {
    setlen(p, 2);
    p->code[0] = (pbc ? 0xE6000002 : 0xE6000000) | (pbw ? 1 : 0);
    p->code[1] = 0;
}

// As SetPriority with `pbc` 0.
void SetDrawStp(DR_STP* p, s32 pbw) {
    setlen(p, 2);
    p->code[0] = pbw ? 0xE6000001 : 0xE6000000;
    p->code[1] = 0;
}

void SetDrawMode(DR_MODE* p, s32 dfe, s32 dtd, s32 tpage, RECT* tw) {
    setlen(p, 2);
    p->code[0] = get_mode(dfe, dtd, (u16)tpage);
    p->code[1] = get_tw(tw);
}

void SetDrawEnv(DR_ENV* dr_env, DRAWENV* env) {
    u32* p = (u32*)dr_env;
    s32 len = 1;
    RECT rect;

    p[len++] = get_cs(env->clip.x, env->clip.y);
    p[len++] =
        get_ce(env->clip.w + env->clip.x - 1, env->clip.y + env->clip.h - 1);
    p[len++] = get_ofs(env->ofs[0], env->ofs[1]);
    p[len++] = get_mode(env->dfe, env->dtd, env->tpage);
    p[len++] = get_tw(&env->tw);
    p[len++] = 0xE6000000;
    if (env->isbg) {
        rect.x = env->clip.x;
        rect.y = env->clip.y;
        rect.w = env->clip.w;
        rect.h = env->clip.h;
        rect.w = LIMIT(rect.w, 0, GEnv.w - 1);
        rect.h = LIMIT(rect.h, 0, GEnv.h - 1);
        rect.x -= env->ofs[0];
        rect.y -= env->ofs[1];
        p[len++] = 0x60000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
        p[len++] = LOW(rect.x);
        p[len++] = LOW(rect.w);
    }
    setlen(p, len - 1);
}

// As SetDrawEnv, but clears a background aligned to 64 pixels with the faster
// fill command (GP0 0x02), which ignores the drawing offset.
static void SetDrawEnv2(DR_ENV* dr_env, DRAWENV* env) {
    u32* p = (u32*)dr_env;
    s32 len = 1;
    RECT rect;

    p[len++] = get_cs(env->clip.x, env->clip.y);
    p[len++] =
        get_ce(env->clip.w + env->clip.x - 1, env->clip.y + env->clip.h - 1);
    p[len++] = get_ofs(env->ofs[0], env->ofs[1]);
    p[len++] = get_mode(env->dfe, env->dtd, env->tpage);
    p[len++] = get_tw(&env->tw);
    p[len++] = 0xE6000000;
    if (env->isbg) {
        rect.x = env->clip.x;
        rect.y = env->clip.y;
        rect.w = env->clip.w;
        rect.h = env->clip.h;
        rect.w = LIMIT(rect.w, 0, GEnv.w - 1);
        rect.h = LIMIT(rect.h, 0, GEnv.h - 1);
        if ((rect.x & 0x3F) || (rect.w & 0x3F)) {
            rect.x -= env->ofs[0];
            rect.y -= env->ofs[1];
            p[len++] = 0x60000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            p[len++] = LOW(rect.x);
            p[len++] = LOW(rect.w);
        } else {
            p[len++] = 0x02000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            p[len++] = LOW(rect.x);
            p[len++] = LOW(rect.w);
        }
    }
    setlen(p, len - 1);
}

// The get_ functions build the drawing setting commands: mode (GP0 0xE1),
// corners of the drawing area (0xE3, 0xE4), offset (0xE5) and texture window
// (0xE2).
static u32 get_mode(s32 dfe, s32 dtd, s32 tpage) {
    return (dtd ? 0xE1000200 : 0xE1000000) | (dfe ? 0x400 : 0) |
           (tpage & 0x9FF);
}

static u32 get_cs(s16 x, s16 y) {
    x = LIMIT(x, 0, GEnv.w - 1);
    y = LIMIT(y, 0, GEnv.h - 1);
    return 0xE3000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

static u32 get_ce(s16 x, s16 y) {
    x = LIMIT(x, 0, GEnv.w - 1);
    y = LIMIT(y, 0, GEnv.h - 1);
    return 0xE4000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

static u32 get_ofs(s16 x, s16 y) {
    return 0xE5000000 | ((y & 0x7FF) << 11) | (x & 0x7FF);
}

static u32 get_tw(RECT* rect) {
    u32 code[4];

    if (rect) {
        code[0] = (rect->x & 0xFF) >> 3;
        code[2] = (-rect->w & 0xFF) >> 3;
        code[1] = (rect->y & 0xFF) >> 3;
        code[3] = (-rect->h & 0xFF) >> 3;
        return 0xE2000000 | (code[1] << 15) | (code[0] << 10) | (code[3] << 5) |
               code[2];
    }
    return 0;
}

static u32 _status(void) { return *s_Gp1; }

// Clears an ordering table with DMA channel 6, each entry linked to the one
// before.
static s32 _otc(u32* ot, s32 n) {
    *s_GpuDmaControl |= 0x08000000;
    *s_OtcChcr = 0;
    *s_OtcMadr = &ot[n - 1];
    *s_OtcBcr = n;
    *s_OtcChcr = 0x11000002;
    set_alarm();
    while (*s_OtcChcr & DMA_BUSY) {
        if (get_alarm()) {
            return -1;
        }
    }
    return n;
}

// The fill command (GP0 0x02) needs a multiple of 64 here; any other rectangle
// is drawn (0x60) with the drawing area opened and then put back.
//! @bug The limits are one below the frame buffer, so clearing all 512 lines or
//! all 1024 columns leaves the last one. LevelLoadingScreen and LevelLoad clear
//! 512 lines.
//! @bug A call that is not queued works on the caller's rectangle, so the
//! limits change it. _dws and _drs do the same. The game does not reach it: its
//! DrawSync callback makes every call queue.
static s32 _clr(RECT* rect, u32 color) {
    rect->w = LIMIT(rect->w, 0, GEnv.w - 1);
    rect->h = LIMIT(rect->h, 0, GEnv.h - 1);
    if ((rect->x & 0x3F) || (rect->w & 0x3F)) {
        s_ClearPrim[0] = ((u32)s_ClearRestorePrim & 0xFFFFFF) | 0x08000000;
        s_ClearPrim[1] = 0xE3000000;
        s_ClearPrim[2] = 0xE4FFFFFF;
        s_ClearPrim[3] = 0xE5000000;
        s_ClearPrim[4] = 0xE6000000;
        s_ClearPrim[5] = 0xE1000000 | (*s_Gp1 & 0x7FF) | ((color >> 31) << 10);
        s_ClearPrim[6] = (color & 0xFFFFFF) | 0x60000000;
        s_ClearPrim[7] = LOW(rect->x);
        s_ClearPrim[8] = LOW(rect->w);
        s_ClearRestorePrim[0] = 0x03FFFFFF;
        s_ClearRestorePrim[1] = _param(3) | 0xE3000000;
        s_ClearRestorePrim[2] = _param(4) | 0xE4000000;
        s_ClearRestorePrim[3] = _param(5) | 0xE5000000;
    } else {
        s_ClearPrim[0] = 0x05FFFFFF;
        s_ClearPrim[1] = 0xE6000000;
        s_ClearPrim[2] = 0xE1000000 | (*s_Gp1 & 0x7FF) | ((color >> 31) << 10);
        s_ClearPrim[3] = (color & 0xFFFFFF) | 0x02000000;
        s_ClearPrim[4] = LOW(rect->x);
        s_ClearPrim[5] = LOW(rect->w);
    }
    _cwc(s_ClearPrim);
    return 0;
}

// Sends pixels: what does not fill a block of 16 words by hand, the rest by
// DMA.
static s32 _dws(RECT* rect, u32* data) {
    s32 words;
    s32 blocks;
    s32 rest;
    // Always 0: with the constant alone the code differs.
    s32 mode = 0;

    set_alarm();
    rect->w = LIMIT(rect->w, 0, GEnv.w);
    rect->h = LIMIT(rect->h, 0, GEnv.h);
    words = (rect->w * rect->h + 1) / 2;
    if (words <= 0) {
        return -1;
    }
    rest = words % 16;
    blocks = words / 16;
    while (!(*s_Gp1 & GPU_READY_CMD)) {
        if (get_alarm()) {
            return -1;
        }
    }
    *s_Gp1 = 0x04000000;
    *s_Gp0 = 0x01000000;
    *s_Gp0 = mode ? 0xB0000000 : 0xA0000000;
    *s_Gp0 = LOW(rect->x);
    *s_Gp0 = LOW(rect->w);
    // `while (rest--)` does not match here nor in _drs.
    while (--rest != -1) {
        *s_Gp0 = *data++;
    }
    if (blocks) {
        *s_Gp1 = 0x04000002;
        *s_GpuDmaMadr = data;
        *s_GpuDmaBcr = (blocks << 16) | 0x10;
        *s_GpuDmaChcr = 0x01000201;
    }
    return 0;
}

static s32 _drs(RECT* rect, u32* data) {
    s32 words;
    s32 blocks;
    s32 rest;

    set_alarm();
    rect->w = LIMIT(rect->w, 0, GEnv.w);
    rect->h = LIMIT(rect->h, 0, GEnv.h);
    words = (rect->w * rect->h + 1) / 2;
    if (words <= 0) {
        return -1;
    }
    rest = words % 16;
    blocks = words / 16;
    while (!(*s_Gp1 & GPU_READY_CMD)) {
        if (get_alarm()) {
            return -1;
        }
    }
    *s_Gp1 = 0x04000000;
    *s_Gp0 = 0x01000000;
    *s_Gp0 = 0xC0000000;
    *s_Gp0 = LOW(rect->x);
    *s_Gp0 = LOW(rect->w);
    while (!(*s_Gp1 & GPU_READY_READ)) {
        if (get_alarm()) {
            return -1;
        }
    }
    while (--rest != -1) {
        *data++ = *s_Gp0;
    }
    if (blocks) {
        *s_Gp1 = 0x04000003;
        *s_GpuDmaMadr = data;
        *s_GpuDmaBcr = (blocks << 16) | 0x10;
        *s_GpuDmaChcr = 0x01000200;
    }
    return 0;
}

static void _ctl(u32 command) {
    *s_Gp1 = command;
    s_GpuCtlBytes[command >> 24] = command;
}

static s32 _getctl(s32 n) { return s_GpuCtlBytes[n]; }

static s32 _cwb(u32* data, s32 n) {
    s32 i;

    *s_Gp1 = 0x04000000;
    for (i = n - 1; i != -1; i--) {
        *s_Gp0 = *data++;
    }
    return 0;
}

static void _cwc(u32* p) {
    *s_Gp1 = 0x04000002;
    *s_GpuDmaMadr = p;
    *s_GpuDmaBcr = 0;
    *s_GpuDmaChcr = 0x01000401;
}

static s32 _param(s32 n) {
    *s_Gp1 = 0x10000000 | n;
    return *s_Gp0 & 0xFFFFFF;
}

static s32 _addque(GpuExec func, void* p1, u32 p2) {
    return _addque2(func, p1, 0, p2);
}

// Runs func(p1, p2) at once if the queue is off, or if it is empty, the GPU DMA
// is idle and there is no DrawSync callback; else queues it. `len` bytes of
// `p1` are copied into the queue; with 0, `p1` must last.
static s32 _addque2(GpuExec func, void* p1, s32 len, u32 p2) {
    s32 i;

    set_alarm();
    while (((_qin + 1) & 0x3F) == _qout) {
        if (get_alarm()) {
            return -1;
        }
        _exeque();
    }
    s_AddqueMask = SetIntrMask(0);
    GEnv.cb_pending = 1;
    if (!GEnv.queue || ((_qin == _qout) && !(*s_GpuDmaChcr & DMA_BUSY) &&
                        (GEnv.drawsync == NULL))) {
        while (!(*s_Gp1 & GPU_READY_CMD)) {
        }
        func(p1, p2);
        SetIntrMask(s_AddqueMask);
        return 0;
    }
    DMACallback(2, _exeque);
    if (len) {
        for (i = 0; i < len / 4; i++) {
            _que[_qin].buf[i] = ((u32*)p1)[i];
        }
        _que[_qin].p1 = (void*)_que[_qin].buf;
    } else {
        _que[_qin].p1 = p1;
    }
    _que[_qin].p2 = p2;
    _que[_qin].func = func;
    _qin = (_qin + 1) & 0x3F;
    SetIntrMask(s_AddqueMask);
    _exeque();
    return (_qin - _qout) & 0x3F;
}

// Runs what is queued until one entry starts a DMA transfer, whose end calls it
// again. The last entry removes that callback unless DrawSyncCallback needs it.
//! @bug When an entry times out, get_alarm empties the queue but _qout still
//! advances, so _qin is 0 and _qout 1, and entries 1 to 63 run again. The game
//! can only reach it if the GPU stops answering in SaveScreenshot.
static s32 _exeque(void) {
    if (*s_GpuDmaChcr & DMA_BUSY) {
        return 1;
    }
    s_ExequeMask = SetIntrMask(0);
    while ((_qin != _qout) && !(*s_GpuDmaChcr & DMA_BUSY)) {
        if ((((_qout + 1) & 0x3F) == _qin) && (GEnv.drawsync == NULL)) {
            DMACallback(2, NULL);
        }
        while (!(*s_Gp1 & GPU_READY_CMD)) {
        }
        _que[_qout].func(_que[_qout].p1, _que[_qout].p2);
        _qout = (_qout + 1) & 0x3F;
    }
    SetIntrMask(s_ExequeMask);
    if ((_qin == _qout) && !(*s_GpuDmaChcr & DMA_BUSY) && GEnv.cb_pending &&
        GEnv.drawsync) {
        GEnv.cb_pending = 0;
        GEnv.drawsync();
    }
    return (_qin - _qout) & 0x3F;
}

static inline s32 _reset(s32 mode) {
    s_ResetMask = SetIntrMask(0);
    _qout = 0;
    _qin = _qout;
    switch (mode & 7) {
    case 0:
    case 5:
        *s_GpuDmaChcr = 0x401;
        *s_GpuDmaControl |= 0x800;
        *s_Gp1 = 0;
        memsetGpu(s_GpuCtlBytes, 0, sizeof(s_GpuCtlBytes));
        memsetGpu((void*)_que, 0, sizeof(_que));
        break;
    case 1:
    case 3:
        *s_GpuDmaChcr = 0x401;
        *s_GpuDmaControl |= 0x800;
        *s_Gp1 = 0x02000000;
        *s_Gp1 = 0x01000000;
        break;
    }
    SetIntrMask(s_ResetMask);
    return !(mode & 7) ? _version(mode) : 0;
}

static s32 _sync(s32 mode) {
    s32 queued;

    if (mode == 0) {
        set_alarm();
        while (_qin != _qout) {
            _exeque();
            if (get_alarm()) {
                return -1;
            }
        }
        while ((*s_GpuDmaChcr & DMA_BUSY) || !(*s_Gp1 & GPU_READY_CMD)) {
            if (get_alarm()) {
                return -1;
            }
        }
        return 0;
    }
    queued = (_qin - _qout) & 0x3F;
    if (queued) {
        _exeque();
    }
    if ((*s_GpuDmaChcr & DMA_BUSY) || !(*s_Gp1 & GPU_READY_CMD)) {
        return queued ? queued : 1;
    }
    return queued;
}

static inline void set_alarm(void) {
    s_AlarmTime = VSync(-1) + 240;
    s_AlarmPolls = 0;
}

// Resets the GPU and gives -1 once the wait has lasted too long. It does not
// start the timeout again.
static s32 get_alarm(void) {
    if ((s_AlarmTime < VSync(-1)) || (s_AlarmPolls++ > 0xF0000)) {
        // The original reads the status once more and drops it.
        *s_Gp1;
        printf("GPU timeout:que=%d,stat=%08x,chcr=%08x,madr=%08x\n",
               (_qin - _qout) & 0x3F, *s_Gp1, *s_GpuDmaChcr, *s_GpuDmaMadr);
        _reset(1);
        return -1;
    }
    return 0;
}

// The GPU type, which picks the frame buffer size: 0 for the old GPU, 1 for the
// new one, 2 for the new one when bit 3 of `mode` is set.
static s32 _version(s32 mode) {
    *s_Gp1 = 0x10000007;
    if ((*s_Gp0 & 0xFFFFFF) != 2) {
        *s_Gp0 = 0xE1001000 | (*s_Gp1 & 0x3FFF);
        *s_Gp0;
        return 0;
    }
    if (!(mode & 8)) {
        return 1;
    }
    *s_Gp1 = 0x09000001;
    return 2;
}

// LoadImage2, StoreImage2, MoveImage2 and DrawOTag2 do not queue: they wait for
// the GPU, but not for what is queued, and start the transfer themselves.
s32 LoadImage2(RECT* rect, u32* p) {
    checkRECT("LoadImage2", rect);
    set_alarm();
    while ((*s_GpuDmaChcr & DMA_BUSY) || !(*s_Gp1 & GPU_READY_CMD)) {
        if (get_alarm()) {
            return -1;
        }
    }
    DMACallback(2, _GPU_ResetCallback);
    s_GpuTablePtr->dws(rect, p);
    return 0;
}

s32 StoreImage2(RECT* rect, u32* p) {
    checkRECT("StoreImage", rect);
    set_alarm();
    while ((*s_GpuDmaChcr & DMA_BUSY) || !(*s_Gp1 & GPU_READY_CMD)) {
        if (get_alarm()) {
            return -1;
        }
    }
    DMACallback(2, _GPU_ResetCallback);
    s_GpuTablePtr->drs(rect, p);
    return 0;
}

//! @bug An empty rectangle is rejected only after _GPU_ResetCallback has taken
//! the place of _exeque, with no transfer to put it back. Nothing calls it.
s32 MoveImage2(RECT* rect, s32 x, s32 y) {
    checkRECT("MoveImage", rect);
    set_alarm();
    while ((*s_GpuDmaChcr & DMA_BUSY) || !(*s_Gp1 & GPU_READY_CMD)) {
        if (get_alarm()) {
            return -1;
        }
    }
    DMACallback(2, _GPU_ResetCallback);
    if ((rect->w == 0) || (rect->h == 0)) {
        return -1;
    }
    s_MoveImagePrim[2] = LOW(rect->x);
    s_MoveImagePrim[3] = (y << 16) | (x & 0xFFFF);
    s_MoveImagePrim[4] = LOW(rect->w);
    s_GpuTablePtr->cwc(s_MoveImagePrim);
    return 0;
}

s32 DrawOTag2(u32* p) {
    if (GEnv.level >= 2) {
        GPU_printf("DrawOTag(%08x)...\n", p);
    }
    set_alarm();
    while ((*s_GpuDmaChcr & DMA_BUSY) || !(*s_Gp1 & GPU_READY_CMD)) {
        if (get_alarm()) {
            return -1;
        }
    }
    DMACallback(2, _GPU_ResetCallback);
    s_GpuTablePtr->cwc(p);
    return 0;
}

void _GPU_ResetCallback(void) { DMACallback(2, _exeque); }

static void memsetGpu(void* ptr, s32 value, s32 num) {
    s32 i;
    u8* p = ptr;

    for (i = num - 1; i != -1; i--) {
        *p++ = value;
    }
}
