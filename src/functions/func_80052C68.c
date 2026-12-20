// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "heap.h"
#include "sprite_table.h"
#include "sprite.h"
#include "script_native.h"

void func_80052C68(void) {
    Sprite obj;
    MATRIX m;
    MATRIX cam;
    MATRIX* saved;
    u8* node;
    u8* p;
    D_8007B2F0_Type* hud;
    s32 size = 0x7D0;

    if (D_800777E0 == 0) {
        return;
    }
    node = HeapAllocTop(size);
    p = node + size - sizeof(POLY_FT4);
    if (node == NULL) {
        return;
    }
    saved = g_CameraMatrix;
    g_CameraMatrix = &cam;
    cam = *saved;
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
    m.t[0] = 0x23 - D_80081258.unk4;
    m.t[1] = 0xCD - D_80081258.unk6;
    hud = &D_8007B2F0;
    if (D_8007B350.words[g_Weapons[D_8007B350.vars.weapon].ammoVar] != 0 ||
        D_8007B350.vars.weapon == 4) {
        p = node + 0x79C;
        p -= func_8005231C(0x23, 0xD7, hud->unk48, p);
        p += 0xC;
        obj.color.c.r = 0x40;
        obj.color.c.g = 0x40;
        obj.color.c.b = 0x40;
        obj.frame = 2;
        obj.sheet = g_SpriteTable[102].sheet;
        p -= SpriteDraw(&obj, &m, (POLY_FT4*)p);
        p -= 0xC;
        obj.color.c.r = 0x80;
        obj.color.c.g = 0x80;
        obj.color.c.b = 0x80;
        func_800524A4(0x18, 0xC2, hud->unk54, p);
        p -= 0x28;
        obj.frame = 1;
        obj.sheet = g_SpriteTable[102].sheet;
        p -= SpriteDraw(&obj, &m, (POLY_FT4*)p);
        obj.frame = 0;
        obj.sheet = g_SpriteTable[102].sheet;
        p -= SpriteDraw(&obj, &m, (POLY_FT4*)p);
    }
    g_CameraMatrix = saved;
    if (p == node + size - sizeof(POLY_FT4)) {
        HeapFree(node);
        return;
    }
    HeapFreeDeferred(HeapShrinkFront(node, p));
}
