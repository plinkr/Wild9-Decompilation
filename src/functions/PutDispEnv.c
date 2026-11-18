// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
DISPENV* PutDispEnv(DISPENV* env) {
    s32 h_start;
    s32 v_start;
    s32 mode;
    s32 v_end;
    s32 h_end;
    s32 clk;
    s32 len;
    volatile RECT* r;

    mode = 0x08000000;
    if (D_80075478.level >= 2) {
        D_80075474(D_800696CC, env);
    }
    D_80075470->ctl(
        0x05000000 | ((env->disp.y & 0x3FF) << 10) | (env->disp.x & 0x3FF));
    r = &D_80075478.disp.disp;
    if (*(s32*)&D_80075478.disp.isinter != *(s32*)&env->isinter ||
        r->x != env->disp.x || r->y != env->disp.y || r->w != env->disp.w ||
        r->h != env->disp.h) {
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
        if (D_80075478.reverse) {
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
        if (env->disp.h <= (env->pad0 ? 288 : 256)) {
        } else {
            mode |= 0x24;
        }
        D_80075470->ctl(mode);
        env->pad0 = 8;
    }
    r = &D_80075478.disp.screen;
    if (r->x != env->screen.x || r->y != env->screen.y ||
        r->w != env->screen.w || r->h != env->screen.h || env->pad0 == 8) {
        env->pad0 = GetVideoMode();
        v_start = env->screen.y + (env->pad0 ? 19 : 16);
        v_end = v_start + (env->screen.h ? env->screen.h : 240);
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
        h_start =
            D_8007554C[env->pad0][clk][0] + env->screen.x * D_80075574[clk];
        len = D_8007554C[env->pad0][clk][1] - D_8007554C[env->pad0][clk][0];
        h_end = h_start + (env->screen.w ? (len * env->screen.w) >> 8 : len);
        if (env->pad0) {
            h_start = h_start < 540 ? 540 : (h_start > 3220 ? 3220 : h_start);
            h_end = h_end < h_start + D_80075574[clk] * 4
                        ? h_start + D_80075574[clk] * 4
                        : (h_end > 3260 ? 3260 : h_end);
            v_start = v_start < 19 ? 19 : (v_start > 303 ? 303 : v_start);
            v_end =
                v_end < v_start + 2 ? v_start + 2 : (v_end > 305 ? 305 : v_end);
        } else {
            h_start = h_start < 500 ? 500 : (h_start > 3250 ? 3250 : h_start);
            h_end = h_end < h_start + D_80075574[clk] * 4
                        ? h_start + D_80075574[clk] * 4
                        : (h_end > 3290 ? 3290 : h_end);
            v_start = v_start < 16 ? 16 : (v_start > 257 ? 257 : v_start);
            v_end =
                v_end < v_start + 2 ? v_start + 2 : (v_end > 258 ? 258 : v_end);
        }
        D_80075470->ctl(
            0x06000000 | ((h_end & 0xFFF) << 12) | (h_start & 0xFFF));
        D_80075470->ctl(
            0x07000000 | ((v_end & 0x3FF) << 10) | (v_start & 0x3FF));
    }
    memcpy((u8*)&D_80075478.disp, (u8*)env, sizeof(DISPENV));
    return env;
}
