// SPDX-License-Identifier: AGPL-3.0-or-later
// The line module (DrawBox to AddLineF2): see lines.h. Its one datum, the
// literal "%ld", replaces the label D_80077520 (config/unit_labels.txt).

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "gte.h"
#include "prim.h"
#include "lines.h"
#include "heap.h"
#include "text.h"

// The frame module's ordering table pointer (frame.h), declared as this
// module saw it: GCC reads an array of at most 8 bytes with the `lw sym`
// macro, so its [0] load stays below the packet stores and the assembler
// splits it into $a1, as in the ROM. A scalar or an incomplete array misses.
extern u32* g_CurOt[1];

// Draws the box with corners `a` and `b`, in the current GTE transform, as
// four outlines. A `color` below 10 is an index into g_TextColors.
void DrawBox(SVECTOR* a, SVECTOR* b, u32 color) {
    SVECTOR v;
    ScreenXy sxy[8];
    ScreenXy xy[4];
    LINE_F4* line;
    s32 i;

    //! @bug The bound is one too high: g_TextColors has 9 entries (TextQueue
    //! checks 9), so colour 9 reads the first word of s_RigAimFacingLeft. No
    //! caller passes it.
    if (color < 10) {
        color = g_TextColors[color].rgb[3];
    }
    line = HeapAllocTop(4 * sizeof(LINE_F4));
    if (line == NULL) {
        return;
    }
    // Queues the packets for HeapFlushDeferred to free with this draw buffer.
    HeapFreeDeferred(line);
    for (i = 0; i < 8; i++) {
        v.vx = (i & 1) ? a->vx : b->vx;
        v.vy = (i & 2) ? a->vy : b->vy;
        v.vz = (i & 4) ? a->vz : b->vz;
        gte_ldv0(&v);
        gte_rtps();
        gte_stsxy(&sxy[i]);
    }
    xy[0] = sxy[4];
    xy[1] = sxy[0];
    xy[2] = sxy[1];
    xy[3] = sxy[5];
    AddLineF4(line, xy, color);
    line++;
    xy[0] = sxy[6];
    xy[1] = sxy[4];
    xy[2] = sxy[5];
    xy[3] = sxy[7];
    AddLineF4(line, xy, color);
    line++;
    xy[0] = sxy[3];
    xy[1] = sxy[7];
    xy[2] = sxy[6];
    xy[3] = sxy[2];
    AddLineF4(line, xy, color);
    xy[0] = sxy[0];
    xy[1] = sxy[2];
    xy[2] = sxy[3];
    xy[3] = sxy[1];
    AddLineF4(line + 1, xy, color);
}

// Draws the box between the world positions `min` and `max` (20.12 fixed point)
// as four outlines and prints `value` at its centre.
void DrawWorldBox(s32* min, s32* max, u32 color, s32 value) {
    SVECTOR v;
    ScreenXy sxy[8];
    ScreenXy xy[4];
    VECTOR half;
    VECTOR mid;
    LINE_F4* line;
    u32 rgb = color;
    s32 i;
    s32 x;

    //! @bug Colour 9 reads past g_TextColors, as in DrawBox.
    if (color < 10) {
        rgb = g_TextColors[color].rgb[3];
    }
    line = HeapAllocTop(4 * sizeof(LINE_F4));
    if (line == NULL) {
        return;
    }
    HeapFreeDeferred(line);
    gte_SetRotMatrix(g_CameraMatrix);
    mid.vx = ((min[0] >> 1) + (max[0] >> 1)) >> 12;
    mid.vy = ((min[1] >> 1) + (max[1] >> 1)) >> 12;
    mid.vz = ((min[2] >> 1) + (max[2] >> 1)) >> 12;
    RotateVectorLarge(&mid, &mid);
    mid.vx += g_CameraMatrix->t[0];
    mid.vy += g_CameraMatrix->t[1];
    mid.vz += g_CameraMatrix->t[2];
    gte_SetTransVector(&mid);
    half.vx = (max[0] - min[0]) >> 13;
    half.vy = (max[1] - min[1]) >> 13;
    half.vz = (max[2] - min[2]) >> 13;
    for (i = 0; i < 8; i++) {
        if (i & 1) {
            v.vx = -half.vx;
        } else {
            v.vx = half.vx;
        }
        if (i & 2) {
            v.vy = -half.vy;
        } else {
            v.vy = half.vy;
        }
        if (i & 4) {
            v.vz = -half.vz;
        } else {
            v.vz = half.vz;
        }
        gte_ldv0(&v);
        gte_rtps();
        gte_stsxy(&sxy[i]);
    }
    xy[0] = sxy[4];
    xy[1] = sxy[0];
    xy[2] = sxy[1];
    xy[3] = sxy[5];
    AddLineF4(line, xy, rgb);
    line++;
    xy[0] = sxy[6];
    xy[1] = sxy[4];
    xy[2] = sxy[5];
    xy[3] = sxy[7];
    AddLineF4(line, xy, rgb);
    line++;
    xy[0] = sxy[3];
    xy[1] = sxy[7];
    xy[2] = sxy[6];
    xy[3] = sxy[2];
    AddLineF4(line, xy, rgb);
    xy[0] = sxy[0];
    xy[1] = sxy[2];
    xy[2] = sxy[3];
    xy[3] = sxy[1];
    AddLineF4(line + 1, xy, rgb);
    v.vx = 0;
    v.vy = 0;
    v.vz = 0;
    gte_ldv0(&v);
    gte_rtps();
    gte_stsxy(&sxy[0]);
    sprintf(g_PrintBuffer, "%ld", value);
    x = sxy[0].v.x;
    TextPrint(g_PrintBuffer, x - strlen(g_PrintBuffer) * 4, sxy[0].v.y, color);
}

LINE_F2* AddLine3D(SVECTOR* pos, u32 color, LINE_F2* line) {
    ScreenXy xy[4]; // Two are used; the ROM reserves 0x10 bytes.
    s32 i;

    for (i = 0; i < 2; i++) {
        gte_ldv0(&pos[i]);
        gte_rtps();
        gte_stsxy(&xy[i]);
    }
    return AddLineF2(line, xy, color);
}

// Not addPrimLen: the terminator store sits between the OT load and the link.
void AddLineF4(LINE_F4* line, ScreenXy* xy, u32 color) {
    u32* ot;

    setSXY0(line, xy[0].word);
    setSXY1(line, xy[1].word);
    setSXY2(line, xy[2].word);
    setSXY3(line, xy[3].word);
    setRGBC0(line, color);
    line->code = 0x4C;
    ot = &g_CurOt[0][10];
    line->pad = 0x55555555;
    line->tag = *ot | 0x06000000;
    *ot = (u32)line & 0xFFFFFF;
}

s32 PointsOffScreen(ScreenXy* xy, s32 count) {
    s32 clip = -1;
    s32 code;
    s32 i;
    s32 maxX = g_Screen.maxX;
    s32 maxY = g_Screen.maxY;
    s16 x;
    s16 y;

    for (i = 0; i < count; i++) {
        x = xy->v.x;
        y = xy->v.y;
        code = x < 0;
        if (y < 0) {
            code |= 4;
        }
        if (maxX < x) {
            code |= 2;
        }
        if (maxY < y) {
            code |= 8;
        }
        clip &= code;
        if (clip == 0) {
            return 0;
        }
        xy++;
    }
    return clip;
}

LINE_F2* AddLineF2(LINE_F2* line, ScreenXy* xy, u32 color) {
    if (PointsOffScreen(xy, 2)) {
        return line;
    }
    setSXY0(line, xy[0].word);
    setSXY1(line, xy[1].word);
    setRGBC0(line, color);
    line->code = 0x40;
    addPrimLen(&g_CurOt[0][10], line, 3);
    return line - 1;
}
