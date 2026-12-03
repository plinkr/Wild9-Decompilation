// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_80052C68(void) {
    D_800278E0_Sprite obj;
    MATRIX m;
    MATRIX cam;
    MATRIX* saved;
    u8* node;
    u8* p;
    D_8007B2F0_Type* hud;
    // !FAKE: a variable keeps `node + size - 0x28` from folding into one add
    // (same as func_80052604).
    s32 size = 0x7D0;

    if (D_800777E0 == 0) {
        return;
    }
    node = func_8001E920(size);
    p = node + 0x7A8;
    if (node == NULL) {
        return;
    }
    saved = D_80077BA4;
    D_80077BA4 = &cam;
    cam = *saved;
    obj.unk4 = 0x100;
    obj.unkC = 4;
    obj.unkD = 0;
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
    if (D_8007B350.words[D_8006E524[D_8007B350.vars.unkE4].unk2] != 0 ||
        D_8007B350.vars.unkE4 == 4) {
        p = node + 0x79C;
        p -= func_8005231C(0x23, 0xD7, hud->unk48, p);
        p += 0xC;
        obj.unk8.c.r = 0x40;
        obj.unk8.c.g = 0x40;
        obj.unk8.c.b = 0x40;
        obj.unkD = 2;
        obj.unk18 = D_8007C8C0[102].obj;
        p -= func_80026B20(&obj, &m, (POLY_FT4*)p);
        p -= 0xC;
        obj.unk8.c.r = 0x80;
        obj.unk8.c.g = 0x80;
        obj.unk8.c.b = 0x80;
        func_800524A4(0x18, 0xC2, hud->unk54, p);
        p -= 0x28;
        obj.unkD = 1;
        obj.unk18 = D_8007C8C0[102].obj;
        p -= func_80026B20(&obj, &m, (POLY_FT4*)p);
        obj.unkD = 0;
        obj.unk18 = D_8007C8C0[102].obj;
        p -= func_80026B20(&obj, &m, (POLY_FT4*)p);
    }
    D_80077BA4 = saved;
    if (p == node + size - 0x28) {
        func_8001EA44(node);
        return;
    }
    func_8001EBF8(func_8001E628(node, p));
}
