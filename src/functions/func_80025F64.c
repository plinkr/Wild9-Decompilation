// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "prim.h"
#include "frame.h"

//! @bug Fills three quads on the stack but links D_80077940, the next packet
//! of the primitive buffer, three times (only its code and tag are written).
void func_80025F64(s32 arg0) {
    POLY_F4 poly[3];

    D_800775B4 = arg0;
    DrawSync(0);
    g_CurDrawEnv->draw.isbg = 0;
    FrameBeginSwapOt();
    g_CurDrawEnv->draw.isbg = 1;
    PutDrawEnv(&g_CurDrawEnv->draw);
    PutDispEnv(&g_CurDrawEnv->disp);

    setXY4(&poly[0], 0x97, 0x61, 0xA9, 0x61, 0x89, 0x6F, 0xB7, 0x6F);
    setRGB0(&poly[0], 0xFF, 0, 0);
    setcode(D_80077940, 0x28);
    addPrimLen(g_CurOt, D_80077940, 5);

    setXY4(&poly[1], 0x97, 0x8F, 0xA9, 0x8F, 0x89, 0x81, 0xB7, 0x81);
    setRGB0(&poly[1], 0xFF, 0, 0);
    setcode(D_80077940, 0x28);
    addPrimLen(g_CurOt, D_80077940, 5);

    setXY4(&poly[2], 0x89, 0x6F, 0xB7, 0x6F, 0x89, 0x81, 0xB7, 0x81);
    setRGB0(&poly[2], 0xFF, 0, 0);
    setcode(D_80077940, 0x28);
    addPrimLen(g_CurOt, D_80077940, 5);

    DrawOTag(g_CurOt + 0x3FF);
    DrawSync(0);
    g_CurDrawEnv->draw.isbg = 0;
    FrameBeginSwapOt();
    PutDrawEnv(&g_CurDrawEnv->draw);
    PutDispEnv(&g_CurDrawEnv->disp);
    SetDispMask(1);
}
