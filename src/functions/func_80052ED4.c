// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "frame.h"
#include "heap.h"
#include "sprite_table.h"
#include "sprite.h"

void func_80052ED4(
    s32 arg0, s32 arg1, void* arg2, func_800539C0_Gauge* gauge, s32 arg4) {
    Sprite obj;
    MATRIX m;
    MATRIX cam;
    MATRIX* saved;
    s32 shift;
    s32 style;
    u8* node;
    u8* p;
    s32 i;
    s32 t;
    s32 size;

    if (D_800777E0 == 0) {
        return;
    }
    shift = 1;
    if (arg1 & 4) {
        arg1 &= ~4;
    } else {
        shift = 0;
    }
    style = 2;
    if (arg1 & 8) {
        arg1 &= ~8;
    } else {
        style = 0;
    }
    // Set here, not at the declaration: there it takes `saved`'s register.
    size = 0x640;
    node = HeapAllocTop(size);
    if (node == NULL) {
        return;
    }
    saved = g_CameraMatrix;
    g_CameraMatrix = &cam;
    cam = *saved;
    p = node + size - sizeof(POLY_FT4);
    switch (arg1) {
    case 0:
        if (D_8007793C > 0) {
            D_8007793C -= 10;
        }
        break;
    case 1:
        if (D_8007793C < 100) {
            D_8007793C += 10;
        }
        break;
    default:
        D_8007793C = 100;
        break;
    }
    if (arg2 != NULL) {
        p -= 0xC;
        p -= func_8005231C(D_8007793C + 0x102 + style, 0x5E, arg2, p);
        p += 0xC;
    }

    obj.scale = 0x100;
    obj.flags = SPRITE_SCREEN;
    obj.frame = 0;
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
    m.t[0] = 0x10C + D_8007793C - D_80081258.unk4;
    m.t[1] = 0x3F - D_80081258.unk6;
    if (shift == 1) {
        m.t[0] -= 2;
        m.t[1] -= 0x35;
    }
    obj.color.c.r = 0x30;
    obj.color.c.g = 0x30;
    obj.color.c.b = 0x30;
    obj.frame = 1;
    obj.sheet = g_SpriteTable[0x63].sheet;
    p -= SpriteDraw(&obj, &m, (POLY_FT4*)p);

    i = 0x6E3 - (gauge->unk0 * 0x28000) / 359640;
    m.t[0] = 0x115 + D_8007793C - D_80081258.unk4;
    m.t[1] = 0x58 - D_80081258.unk6;
    if (shift == 1) {
        m.t[0] -= 1;
        m.t[1] -= 0x35;
    }
    m.m[0][0] = (D_8006FE08[i & 0xFFF] << 16) >> 17;
    m.m[1][0] = D_8006FE08[i & 0xFFF] >> 17;
    m.m[2][0] = 0;
    m.m[0][1] = -D_8006FE08_HI(i & 0xFFF) >> 1;
    m.m[1][1] = (D_8006FE08[i & 0xFFF] << 16) >> 17;
    m.m[2][1] = 0;
    m.m[0][2] = 0;
    m.m[1][2] = 0;
    m.m[2][2] = 0x1000;
    obj.color.c.r = 0x80;
    obj.color.c.g = 0x80;
    obj.color.c.b = 0x80;
    obj.frame = 0;
    obj.sheet = g_SpriteTable[0x9A].sheet;
    p -= SpriteDraw(&obj, &m, (POLY_FT4*)p);

    m.t[2] = 1;
    m.t[0] = 0x132 + D_8007793C - D_80081258.unk4;
    m.t[1] = 0x59 - D_80081258.unk6;
    if (shift == 1) {
        m.t[0] -= 2;
        m.t[1] -= 0x35;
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
    obj.color.c.r = 0;
    obj.color.c.b = 0;
    if (gauge->unk0 < 0x14E &&
        !((g_LogicFrameCount >> 1) & (gauge->unk0 / 111))) {
        obj.frame = 0;
        obj.color.c.g = 0x80;
    } else {
        t = g_LogicFrameCount & 0xF;
        if (t >= 8) {
            t = 0x10 - t;
        }
        t <<= 3;
        t += 0x80;
        obj.color.c.g = t;
        obj.frame = 1;
    }
    obj.sheet = g_SpriteTable[0x99].sheet;
    p -= SpriteDraw(&obj, &m, (POLY_FT4*)p);

    if (arg4 == 1) {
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
    m.t[0] = 0x10C + D_8007793C - D_80081258.unk4;
    m.t[1] = 0x3F - D_80081258.unk6;
    if (shift == 1) {
        m.t[0] += 0x14;
        m.t[1] -= 0x1B;
    }
    obj.frame = arg0;
    obj.sheet = g_SpriteTable[0x63].sheet;
    p -= SpriteDraw(&obj, &m, (POLY_FT4*)p);

    if (p == node + size - sizeof(POLY_FT4)) {
        HeapFree(node);
    } else {
        HeapFreeDeferred(HeapShrinkFront(node, p));
    }
    g_CameraMatrix = saved;
}
