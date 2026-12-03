// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_80052ED4(
    s32 arg0, s32 arg1, void* arg2, func_800539C0_Gauge* gauge, s32 arg4) {
    D_800278E0_Sprite obj;
    MATRIX m;
    MATRIX cam;
    MATRIX* saved;
    s32 shift;
    s32 style;
    u8* node;
    u8* p;
    s32* sc;
    // !FAKE: a separate base pointer makes the table address load first.
    s32* tbl;
    s32 i;
    s32 t;
    // !FAKE: a variable keeps `node + size - 0x28` from folding into one add.
    s32 size = 0x640;
    // !FAKE: one temporary per position, else GCC folds `a - (b - c)` or
    // allocates a shared one to another register.
    s32 x1;
    s32 x2;
    s32 x3;
    s32 x4;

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
    node = func_8001E920(size);
    if (node == NULL) {
        return;
    }
    saved = D_80077BA4;
    D_80077BA4 = &cam;
    cam = *saved;
    p = node + 0x618;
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
    m.t[2] = 1;
    x1 = D_80081258.unk4 - 0x10C;
    m.t[0] = D_8007793C - x1;
    m.t[1] = 0x3F - D_80081258.unk6;
    if (shift == 1) {
        m.t[0] -= 2;
        m.t[1] -= 0x35;
    }
    obj.unk8.c.r = 0x30;
    obj.unk8.c.g = 0x30;
    obj.unk8.c.b = 0x30;
    obj.unkD = 1;
    obj.unk18 = D_8007C8C0[0x63].obj;
    p -= func_80026B20(&obj, &m, (POLY_FT4*)p);

    i = 0x6E3 - (gauge->unk0 * 0x28000) / 359640;
    x2 = D_80081258.unk4 - 0x115;
    m.t[0] = D_8007793C - x2;
    m.t[1] = 0x58 - D_80081258.unk6;
    if (shift == 1) {
        m.t[0] -= 1;
        m.t[1] -= 0x35;
    }
    tbl = D_8006FE08;
    sc = &tbl[i & 0xFFF];
    m.m[0][0] = (*sc << 16) >> 17;
    m.m[1][0] = *sc >> 17;
    m.m[2][0] = 0;
    m.m[0][1] = -(*sc >> 16) >> 1;
    m.m[1][1] = (*sc << 16) >> 17;
    m.m[2][1] = 0;
    m.m[0][2] = 0;
    m.m[1][2] = 0;
    m.m[2][2] = 0x1000;
    obj.unk8.c.r = 0x80;
    obj.unk8.c.g = 0x80;
    obj.unk8.c.b = 0x80;
    obj.unkD = 0;
    obj.unk18 = D_8007C8C0[0x9A].obj;
    p -= func_80026B20(&obj, &m, (POLY_FT4*)p);

    m.t[2] = 1;
    x3 = D_80081258.unk4 - 0x132;
    m.t[0] = D_8007793C - x3;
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
    obj.unk8.c.r = 0;
    obj.unk8.c.b = 0;
    if (gauge->unk0 < 0x14E && !((D_8007755C >> 1) & (gauge->unk0 / 111))) {
        obj.unkD = 0;
        obj.unk8.c.g = 0x80;
    } else {
        t = D_8007755C & 0xF;
        if (t >= 8) {
            t = 0x10 - t;
        }
        t <<= 3;
        t += 0x80;
        obj.unk8.c.g = t;
        obj.unkD = 1;
    }
    obj.unk18 = D_8007C8C0[0x99].obj;
    p -= func_80026B20(&obj, &m, (POLY_FT4*)p);

    if (arg4 == 1) {
        t = D_8007755C & 0xF;
        if (t >= 8) {
            t = 0x10 - t;
        }
        t <<= 3;
        t += 0x80;
        obj.unk8.c.r = t;
        obj.unk8.c.g = t;
        obj.unk8.c.b = t;
    } else {
        obj.unk8.c.r = 0x80;
        obj.unk8.c.g = 0x80;
        obj.unk8.c.b = 0x80;
    }
    x4 = D_80081258.unk4 - 0x10C;
    m.t[0] = D_8007793C - x4;
    m.t[1] = 0x3F - D_80081258.unk6;
    if (shift == 1) {
        m.t[0] += 0x14;
        m.t[1] -= 0x1B;
    }
    obj.unkD = arg0;
    // !FAKE: read as an array so its lui is scheduled before `move a2`.
    obj.unk18 = D_8007C8C0[0x63].obj;
    p -= func_80026B20(&obj, &m, (POLY_FT4*)p);

    if (p == node + size - sizeof(POLY_FT4)) {
        func_8001EA44(node);
    } else {
        func_8001EBF8(func_8001E628(node, p));
    }
    D_80077BA4 = saved;
}
