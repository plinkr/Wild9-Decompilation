// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "frame.h"
#include "heap.h"
#include "sprite_table.h"
#include "sprite.h"

// Draws the `digits` counter and sheets 98, 154 (rotated by `gauge->unk0`)
// and 153; a sibling of func_80052ED4.
void func_80053440(
    s32 arg0, s32* digits, func_800539C0_Gauge* gauge, s32 arg3) {
    Sprite obj;
    MATRIX m;
    MATRIX cam;
    MATRIX* saved;
    u8* node;
    u8* p;
    // Needle angle and blink level: dying in 3 places, t gets the ROM's $a2.
    s32 t;
    s32 size = 0x640;

    if (D_800777E0 == 0) {
        return;
    }
    node = HeapAllocTop(size);
    if (node == NULL) {
        return;
    }
    saved = g_CameraMatrix;
    g_CameraMatrix = &cam;
    cam = *saved;
    p = node + size - sizeof(POLY_FT4);
    p -= 0xC;
    p -= func_8005231C(0x3A, 0x5C, digits, p);
    p += 0xC;

    obj.scale = 0x100;
    obj.flags = SPRITE_SCREEN;
    obj.frame = arg0;
    m.m[0][0] = 0x1000;
    m.m[1][0] = 0;
    m.m[2][0] = 0;
    m.m[0][1] = 0;
    m.m[1][1] = 0x1000;
    m.m[2][1] = 0;
    m.m[0][2] = 0;
    m.m[1][2] = 0;
    m.m[2][2] = 0x1000;
    m.t[2] = 1;
    m.t[0] = 0x35 - D_80081258.unk4;
    m.t[1] = 0x3D - D_80081258.unk6;
    obj.color.c.r = 0x30;
    obj.color.c.g = 0x30;
    obj.color.c.b = 0x30;
    obj.frame = arg0 + 1;
    obj.sheet = g_SpriteTable[0x62].sheet;
    p -= SpriteDraw(&obj, &m, (POLY_FT4*)p);

    t = (gauge->unk0 * 0x28000) / 359640 - 0x2E3;
    m.t[0] = 0x2E - D_80081258.unk4;
    m.t[1] = 0x56 - D_80081258.unk6;
    m.m[0][0] = (D_8006FE08[t & 0xFFF] << 16) >> 17;
    m.m[1][0] = D_8006FE08[t & 0xFFF] >> 17;
    m.m[2][0] = 0;
    m.m[0][1] = -D_8006FE08_HI(t & 0xFFF) >> 1;
    m.m[1][1] = (D_8006FE08[t & 0xFFF] << 16) >> 17;
    m.m[2][1] = 0;
    m.m[0][2] = 0;
    m.m[1][2] = 0;
    m.m[2][2] = 0x1000;
    obj.color.c.r = 0x80;
    obj.color.c.g = 0x80;
    obj.color.c.b = 0x80;
    obj.frame = arg0;
    obj.sheet = g_SpriteTable[0x9A].sheet;
    p -= SpriteDraw(&obj, &m, (POLY_FT4*)p);

    m.t[2] = 1;
    m.m[0][0] = 0x1000;
    m.m[1][0] = 0;
    m.m[2][0] = 0;
    m.m[0][1] = 0;
    m.m[1][1] = 0x1000;
    m.m[2][1] = 0;
    m.m[0][2] = 0;
    m.m[1][2] = 0;
    m.m[2][2] = 0x1000;
    m.t[0] = 0x31 - D_80081258.unk4;
    m.t[1] = 0x57 - D_80081258.unk6;
    if (gauge->unk0 < 0x14E &&
        !((g_LogicFrameCount >> 1) & (gauge->unk0 / 111))) {
        obj.frame = arg0;
    } else {
        t = g_LogicFrameCount & 0xF;
        if (t >= 8) {
            t = 0x10 - t;
        }
        t <<= 3;
        t += 0x80;
        obj.color.c.r = t;
        obj.color.c.g = t;
        obj.color.c.b = t;
        obj.frame = arg0 + 1;
    }
    obj.sheet = g_SpriteTable[0x99].sheet;
    p -= SpriteDraw(&obj, &m, (POLY_FT4*)p);

    if (arg3 == 1) {
        t = g_LogicFrameCount & 0xF;
        if (t >= 8) {
            t = 0x10 - t;
        }
        t <<= 3;
        t += 0x80;
        obj.color.c.r = t;
        obj.color.c.g = t;
        obj.color.c.b = t;
    } else {
        obj.color.c.r = 0x80;
        obj.color.c.g = 0x80;
        obj.color.c.b = 0x80;
    }
    m.m[0][0] = 0x1000;
    m.m[1][0] = 0;
    m.m[2][0] = 0;
    m.m[0][1] = 0;
    m.m[1][1] = 0x1000;
    m.m[2][1] = 0;
    m.m[0][2] = 0;
    m.m[1][2] = 0;
    m.m[2][2] = 0x1000;
    obj.frame = arg0;
    m.t[0] = 0x35 - D_80081258.unk4;
    m.t[1] = 0x3D - D_80081258.unk6;
    obj.sheet = g_SpriteTable[0x62].sheet;
    p -= SpriteDraw(&obj, &m, (POLY_FT4*)p);

    if (p == node + size - sizeof(POLY_FT4)) {
        HeapFree(node);
    } else {
        HeapFreeDeferred(HeapShrinkFront(node, p));
    }
    g_CameraMatrix = saved;
}
