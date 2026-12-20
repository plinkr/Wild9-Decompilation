// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "frame.h"
#include "heap.h"
#include "sprite_table.h"
#include "sprite.h"

// Rotation about z by `angle` at half scale, from the sine/cosine table.
#define FUNC_80052604_ROTZ(mat, angle)                                         \
    {                                                                          \
        s32* sc = &D_8006FE08[(angle) & 0xFFF];                                \
                                                                               \
        (mat).m[0][0] = (*sc << 16) >> 17;                                     \
        (mat).m[1][0] = *sc >> 17;                                             \
        (mat).m[2][0] = 0;                                                     \
        (mat).m[0][1] = -(*sc >> 16) >> 1;                                     \
        (mat).m[1][1] = (*sc << 16) >> 17;                                     \
        (mat).m[2][1] = 0;                                                     \
        (mat).m[0][2] = 0;                                                     \
        (mat).m[1][2] = 0;                                                     \
        (mat).m[2][2] = 0x1000;                                                \
    }

void func_80052604(void) {
    Sprite obj;
    MATRIX m;
    MATRIX cam;
    MATRIX* saved;
    u8* node;
    u8* p;
    s32 i;
    s32 size = 0x7D0;
    D_8007B2F0_Type* hud;
    s32 t;

    if (D_800777E0 == 0) {
        return;
    }
    node = HeapAllocTop(size);
    p = node + size - sizeof(func_800524A4_Quad);
    if (node == NULL) {
        return;
    }
    hud = &D_8007B2F0;
    saved = g_CameraMatrix;
    g_CameraMatrix = &cam;
    cam = *saved;
    p -= func_8005231C(0x67, 0x1F, hud->unk3C, p);
    p -= func_8005231C(0x19, 0x1F, hud->unk30, p);
    p += sizeof(func_800524A4_Quad) - sizeof(POLY_FT4);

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
    obj.color.c.r = 0x80;
    obj.color.c.g = 0x80;
    obj.color.c.b = 0x80;
    obj.frame = 2;
    m.t[0] = 0x40 - D_80081258.unk4;
    m.t[1] = 0x22 - D_80081258.unk6;
    obj.sheet = g_SpriteTable[0x96].sheet;
    p -= SpriteDraw(&obj, &m, (POLY_FT4*)p);

    obj.color.c.r = 0x30;
    obj.color.c.g = 0x30;
    obj.color.c.b = 0x30;
    obj.frame = 0;
    obj.sheet = g_SpriteTable[0x97].sheet;
    p -= SpriteDraw(&obj, &m, (POLY_FT4*)p);

    if (D_8007B350.vars.rigRedBeam != 0) {
        obj.frame = 1;
        obj.sheet = g_SpriteTable[0x98].sheet;
        p -= SpriteDraw(&obj, &m, (POLY_FT4*)p);
    }
    obj.frame = 0;
    obj.sheet = g_SpriteTable[0x98].sheet;
    p -= SpriteDraw(&obj, &m, (POLY_FT4*)p);

    obj.color.c.r = 0x80;
    obj.color.c.g = 0x80;
    obj.color.c.b = 0x80;
    m.t[1] = 0x22 - D_80081258.unk6;
    i = (hud->unk1C.unk0 * 0x28000) / 359640 - 0x2E3;
    FUNC_80052604_ROTZ(m, i);
    obj.sheet = g_SpriteTable[0x9A].sheet;
    p -= SpriteDraw(&obj, &m, (POLY_FT4*)p);

    m.t[1] = 0x22 - D_80081258.unk6;
    i = 0x6E3 - (hud->unk8.unk0 * 0x28000) / 360000;
    FUNC_80052604_ROTZ(m, i);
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
    m.t[0] = 0x40 - D_80081258.unk4;
    m.t[1] = 0x22 - D_80081258.unk6;
    if (hud->unk0 < 0x14E && !((g_LogicFrameCount >> 1) & (hud->unk0 / 111))) {
        obj.frame = 0;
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
        obj.frame = 1;
    }
    obj.sheet = g_SpriteTable[0x99].sheet;
    p -= SpriteDraw(&obj, &m, (POLY_FT4*)p);

    obj.frame = 1;
    if (D_8007B350.vars.rigRedBeam != 0) {
        obj.frame = 3;
    }
    if (D_8007B350.vars.unk324 != 0) {
        obj.frame = 2;
    }
    if (hud->unk4 < 0x14E && g_LogicFrameCount % 8 >= hud->unk4 / 42) {
        obj.color.c.r = 0x80;
        obj.color.c.g = 0x80;
        obj.color.c.b = 0x80;
        obj.frame = 0;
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
    }
    obj.sheet = g_SpriteTable[0x9C].sheet;
    p -= SpriteDraw(&obj, &m, (POLY_FT4*)p);

    obj.color.c.r = 0x80;
    obj.color.c.g = 0x80;
    obj.color.c.b = 0x80;
    obj.frame = 0;
    obj.sheet = g_SpriteTable[0x96].sheet;
    p -= SpriteDraw(&obj, &m, (POLY_FT4*)p);

    obj.frame = 1;
    obj.sheet = g_SpriteTable[0x96].sheet;
    p -= SpriteDraw(&obj, &m, (POLY_FT4*)p);

    g_CameraMatrix = saved;
    if (p == node + size - sizeof(POLY_FT4)) {
        HeapFree(node);
        return;
    }
    HeapFreeDeferred(HeapShrinkFront(node, p));
}
