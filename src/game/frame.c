// SPDX-License-Identifier: AGPL-3.0-or-later
// The frame module (FrameBeginSwapOt to IrisTransitionDraw): see frame.h.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "prim.h"
#include "frame.h"
#include "sprite_table.h"

s32 g_LogicFrameCount = 0;
s8 g_DrawBufferIndex = 0;

// Tentative definitions: commons in the ROM. Only this module uses g_Iris,
// but it lies among the large commons, after the `.lcomm` statics of every
// object, so the original did not define it `static`.
FrameEnv* g_CurDrawEnv;
u32* g_CurOt;
Iris g_Iris;

void FrameBeginSwapOt(void) {
    if (!g_ScriptGlobals.vars.pauseFlags) {
        g_LogicFrameCount++;
    }
    g_DrawBufferIndex = (g_DrawBufferIndex + 1) & 1;
    g_CurDrawEnv = &g_FrameEnvs[g_DrawBufferIndex];
    g_CurOt = g_OrderingTables[g_DrawBufferIndex];
    ClearOTagR(g_CurOt, OT_LENGTH);
}

// Nothing calls it.
s32 StringsDiffer(s8* a, s8* b) {
    while (*a != 0) {
        if (*a++ != *b) {
            return 1;
        }
        b++;
    }
    return *b != 0;
}

void IrisOpenFromClosed(void) {
    g_Iris.active = 0;
    g_Iris.radius = 0;
    IrisOpenStart();
}

void IrisOpenStart(void) {
    g_Iris.active = 1;
    g_Iris.unk1 = 0x2B;
    g_Iris.accel = 1;
    g_Iris.speed = 16;
}

void IrisCloseStart(void) {
    g_Iris.active = 1;
    g_Iris.unk1 = 0x2B;
    g_Iris.speed = -8 - g_Iris.accel * 15;
}

void IrisTransitionTick(void) {
    if (g_Iris.active & 1) {
        IrisTransitionDraw();
        g_Iris.radius += g_Iris.speed;
        g_Iris.speed += g_Iris.accel;
        if (g_Iris.speed > 0) {
            if (g_Iris.radius >= 256) {
                g_Iris.radius = 255;
                g_Iris.active = 0;
                g_ScriptGlobals.vars.irisNotOpen = 0;
            }
        } else {
            if (g_Iris.speed > -g_Iris.accel) {
                g_Iris.speed = -g_Iris.accel - 1;
            }
            if (g_Iris.radius < 0) {
                g_Iris.radius = 0;
                g_Iris.active = 0;
            }
        }
    } else if (g_Iris.radius == 0) {
        IrisTransitionDraw();
    }
    switch (g_ScriptGlobals.vars.irisRequest) {
    case IRIS_CLOSE:
        IrisCloseStart();
        g_ScriptGlobals.vars.irisRequest = IRIS_RUNNING;
        g_ScriptGlobals.vars.irisNotOpen = 1;
        break;
    case IRIS_NONE:
        break;
    case IRIS_OPEN:
        IrisOpenStart();
        g_ScriptGlobals.vars.irisRequest = IRIS_RUNNING;
        break;
    case IRIS_RUNNING:
        if (!(g_Iris.active & 1)) {
            g_ScriptGlobals.vars.irisRequest = IRIS_NONE;
        }
        break;
    }
}

void IrisTransitionDraw(void) {
    SpriteSheet* sheet;
    SpriteFrame* frame;
    POLY_FT4* window;
    POLY_F4* mask;

    sheet = g_SpriteTable[SHEET_IRIS].sheet;
    if (sheet == NULL) {
        return;
    }
    window = &g_Iris.window[g_DrawBufferIndex];
    window->x0 = g_Screen.centerX - g_Iris.radius;
    window->y0 = g_Screen.centerY - g_Iris.radius;
    window->x1 = g_Screen.centerX + g_Iris.radius;
    window->y1 = g_Screen.centerY - g_Iris.radius;
    window->x2 = g_Screen.centerX - g_Iris.radius;
    window->y2 = g_Screen.centerY + g_Iris.radius;
    window->x3 = g_Screen.centerX + g_Iris.radius;
    window->y3 = g_Screen.centerY + g_Iris.radius;
    window->r0 = 128;
    window->g0 = 128;
    window->b0 = 128;
    frame = sheet->frames;
    window->tpage = frame->tpage;
    window->clut = frame->clut;
    window->u0 = frame->u0;
    window->v0 = frame->v0;
    window->u1 = frame->u1;
    window->v1 = frame->v0;
    window->u2 = frame->u0;
    window->v2 = frame->v1;
    window->u3 = frame->u1;
    window->v3 = frame->v1;
    window->code = 0x2E;
    addPrimLen(g_CurOt, window, 9);

    if (g_DrawBufferIndex) {
        mask = g_Iris.masks[0];
    } else {
        mask = g_Iris.masks[1];
    }
    if (window->x0 > 0) {
        mask->r0 = 0;
        mask->g0 = 0;
        mask->b0 = 0;
        mask->x0 = mask->x2 = 0;
        mask->y0 = mask->y1 = 0;
        mask->x1 = mask->x3 = window->x0 + 1;
        mask->y2 = mask->y3 = g_Screen.height;
        mask->code = 0x28;
        addPrimLen(g_CurOt, mask, 5);
        mask++;
    }
    if (window->x1 < g_Screen.width) {
        mask->r0 = 0;
        mask->g0 = 0;
        mask->b0 = 0;
        mask->x0 = mask->x2 = window->x1;
        mask->y0 = mask->y1 = 0;
        mask->x1 = mask->x3 = g_Screen.width;
        mask->y2 = mask->y3 = g_Screen.height;
        mask->code = 0x28;
        addPrimLen(g_CurOt, mask, 5);
        mask++;
    }
    if (window->y0 > 0) {
        mask->r0 = 0;
        mask->g0 = 0;
        mask->b0 = 0;
        mask->x0 = mask->x2 = window->x0;
        mask->x1 = mask->x3 = window->x1;
        mask->y0 = mask->y1 = 0;
        mask->y2 = mask->y3 = window->y0 + 1;
        mask->code = 0x28;
        addPrimLen(g_CurOt, mask, 5);
        mask++;
    }
    if (window->y2 < g_Screen.height) {
        mask->r0 = 0;
        mask->g0 = 0;
        mask->b0 = 0;
        mask->x0 = mask->x2 = window->x0;
        mask->x1 = mask->x3 = window->x1;
        mask->y0 = mask->y1 = window->y2;
        mask->y2 = mask->y3 = g_Screen.height;
        mask->code = 0x28;
        addPrimLen(g_CurOt, mask, 5);
    }
}
