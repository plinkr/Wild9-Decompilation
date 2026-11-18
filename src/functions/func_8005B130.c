// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
void func_8005B130(DR_ENV* dr_env, DRAWENV* env) {
    DR_ENV* dr;
    s32 len;
    RECT rect;
    u16 w, h;

    len = 1;
    dr = dr_env;
    ((u32*)dr)[len++] = func_8005B3C0(env->clip.x, env->clip.y);
    ((u32*)dr)[len++] = func_8005B458(
        env->clip.w + env->clip.x - 1, env->clip.y + env->clip.h - 1);
    ((u32*)dr)[len++] = func_8005B4F0(env->ofs[0], env->ofs[1]);
    ((u32*)dr)[len++] = func_8005B3A0(env->dfe, env->dtd, env->tpage);
    ((u32*)dr)[len++] = func_8005B50C(&env->tw);
    ((u32*)dr)[len++] = 0xE6000000;
    if (env->isbg) {
        rect.x = env->clip.x;
        rect.y = env->clip.y;
        rect.w = env->clip.w;
        rect.h = env->clip.h;
        if (rect.w >= 0) {
            if (D_80075478.w - 1 < rect.w) {
                w = D_80075478.w - 1;
            } else {
                w = rect.w;
            }
        } else {
            w = 0;
        }
        rect.w = w;
        if (rect.h >= 0) {
            if (D_80075478.h - 1 < rect.h) {
                h = D_80075478.h - 1;
            } else {
                h = rect.h;
            }
        } else {
            h = 0;
        }
        rect.h = h;
        if (rect.x & 0x3F || rect.w & 0x3F) {
            rect.x -= env->ofs[0];
            rect.y -= env->ofs[1];
            ((u32*)dr)[len++] =
                0x60000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            ((u32*)dr)[len++] = *(u32*)&rect.x;
            ((u32*)dr)[len++] = *(u32*)&rect.w;
        } else {
            ((u32*)dr)[len++] =
                0x02000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            ((u32*)dr)[len++] = *(u32*)&rect.x;
            ((u32*)dr)[len++] = *(u32*)&rect.w;
        }
    }
    ((P_TAG*)dr)->len = (u8)(len - 1);
}
