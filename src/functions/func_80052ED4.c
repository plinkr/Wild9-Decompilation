// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

typedef struct {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    u8 r;
    u8 g;
    u8 b;
    u8 padB;
    u8 flags;
    u8 frame;
    u8 padE[2];
    s32 sxy;
    u8 pad14[4];
    void* sheet;
} func_80052ED4_Obj;

typedef struct {
    u8 pad[0x28];
} func_80052ED4_Prim;

void func_80052ED4(s32 arg0, s32 arg1, void* arg2, s32* arg3, s32 arg4) {
    func_80052ED4_Obj obj;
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
    obj.flags = 4;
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
    x1 = D_80081258[2] - 0x10C;
    m.t[0] = D_8007793C - x1;
    m.t[1] = 0x3F - D_80081258[3];
    if (shift == 1) {
        m.t[0] -= 2;
        m.t[1] -= 0x35;
    }
    obj.r = 0x30;
    obj.g = 0x30;
    obj.b = 0x30;
    obj.frame = 1;
    obj.sheet = D_8007C8C0[0x63].obj;
    p -= func_80026B20((func_80026B20_Obj*)&obj, &m, (func_80026B20_Prim*)p);

    i = 0x6E3 - (*arg3 * 0x28000) / 359640;
    x2 = D_80081258[2] - 0x115;
    m.t[0] = D_8007793C - x2;
    m.t[1] = 0x58 - D_80081258[3];
    if (shift == 1) {
        m.t[0] -= 1;
        m.t[1] -= 0x35;
    }
    tbl = D_8006FE08;
    sc = &tbl[i & 0xFFF];
    m.m[0][0] = (*sc << 16) >> 17;
    m.m[1][0] = *sc >> 17;
    m.m[2][0] = 0;
    m.m[0][1] = -((s16*)sc)[1] >> 1;
    m.m[1][1] = (*sc << 16) >> 17;
    m.m[2][1] = 0;
    m.m[0][2] = 0;
    m.m[1][2] = 0;
    m.m[2][2] = 0x1000;
    obj.r = 0x80;
    obj.g = 0x80;
    obj.b = 0x80;
    obj.frame = 0;
    obj.sheet = D_8007C8C0[0x9A].obj;
    p -= func_80026B20((func_80026B20_Obj*)&obj, &m, (func_80026B20_Prim*)p);

    m.t[2] = 1;
    x3 = D_80081258[2] - 0x132;
    m.t[0] = D_8007793C - x3;
    m.t[1] = 0x59 - D_80081258[3];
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
    obj.r = 0;
    obj.b = 0;
    if (*arg3 < 0x14E && !((D_8007755C >> 1) & (*arg3 / 111))) {
        obj.frame = 0;
        obj.g = 0x80;
    } else {
        t = D_8007755C & 0xF;
        if (t >= 8) {
            t = 0x10 - t;
        }
        t <<= 3;
        t += 0x80;
        obj.g = t;
        obj.frame = 1;
    }
    obj.sheet = (void*)D_8007CD88;
    p -= func_80026B20((func_80026B20_Obj*)&obj, &m, (func_80026B20_Prim*)p);

    if (arg4 == 1) {
        t = D_8007755C & 0xF;
        if (t >= 8) {
            t = 0x10 - t;
        }
        t <<= 3;
        t += 0x80;
        obj.r = t;
        obj.g = t;
        obj.b = t;
    } else {
        obj.r = 0x80;
        obj.g = 0x80;
        obj.b = 0x80;
    }
    x4 = D_80081258[2] - 0x10C;
    m.t[0] = D_8007793C - x4;
    m.t[1] = 0x3F - D_80081258[3];
    if (shift == 1) {
        m.t[0] += 0x14;
        m.t[1] -= 0x1B;
    }
    obj.frame = arg0;
    // !FAKE: read as an array so its lui is scheduled before `move a2`.
    obj.sheet = (void*)D_8007CBD8[0];
    p -= func_80026B20((func_80026B20_Obj*)&obj, &m, (func_80026B20_Prim*)p);

    if (p == node + size - sizeof(func_80052ED4_Prim)) {
        func_8001EA44(node);
    } else {
        func_8001EBF8(func_8001E628(node, p));
    }
    D_80077BA4 = saved;
}
