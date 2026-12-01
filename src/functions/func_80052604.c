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
} func_80052604_Obj;

void func_80052604(void) {
    func_80052604_Obj obj;
    MATRIX m;
    MATRIX cam;
    MATRIX* saved;
    u8* node;
    u8* p;
    s32* sc;
    // !FAKE: one pointer per block, a shared one changes register allocation.
    s32* sc2;
    s32 i;
    // !FAKE: a variable keeps `node + size - 0x28` from folding into one add.
    s32 size = 0x7D0;
    // !FAKE: a local copy of the address is spilled and rematerialized at each
    // use (lui/addiu into a temporary), like the ROM.
    s32* gs;
    s32 t;

    if (D_800777E0 == 0) {
        return;
    }
    node = func_8001E920(size);
    p = node + 0x79C;
    if (node == NULL) {
        return;
    }
    gs = D_8007B2F0;
    saved = D_80077BA4;
    D_80077BA4 = &cam;
    cam = *saved;
    p -= func_8005231C(0x67, 0x1F, (u8*)gs + 0x3C, p);
    p -= func_8005231C(0x19, 0x1F, (u8*)gs + 0x30, p);
    p += 0xC;

    obj.unk4 = 0x100;
    obj.flags = 4;
    // !FAKE: the ROM keeps this dead store; it survives only when the
    // overwrite below comes after the matrix setup.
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
    obj.r = 0x80;
    obj.g = 0x80;
    obj.b = 0x80;
    obj.frame = 2;
    m.t[0] = 0x40 - D_80081258[2];
    m.t[1] = 0x22 - D_80081258[3];
    obj.sheet = D_8007C8C0[0x96].obj;
    p -= func_80026B20((func_80026B20_Obj*)&obj, &m, (func_80026B20_Prim*)p);

    obj.r = 0x30;
    obj.g = 0x30;
    obj.b = 0x30;
    obj.frame = 0;
    obj.sheet = D_8007C8C0[0x97].obj;
    p -= func_80026B20((func_80026B20_Obj*)&obj, &m, (func_80026B20_Prim*)p);

    if (D_8007B638[0] != 0) {
        obj.frame = 1;
        obj.sheet = D_8007C8C0[0x98].obj;
        p -=
            func_80026B20((func_80026B20_Obj*)&obj, &m, (func_80026B20_Prim*)p);
    }
    obj.frame = 0;
    obj.sheet = D_8007C8C0[0x98].obj;
    p -= func_80026B20((func_80026B20_Obj*)&obj, &m, (func_80026B20_Prim*)p);

    obj.r = 0x80;
    obj.g = 0x80;
    obj.b = 0x80;
    m.t[1] = 0x22 - D_80081258[3];
    i = (gs[7] * 0x28000) / 359640 - 0x2E3;
    sc = &D_8006FE08[i & 0xFFF];
    m.m[0][0] = (*sc << 16) >> 17;
    m.m[1][0] = *sc >> 17;
    m.m[2][0] = 0;
    m.m[0][1] = -((s16*)sc)[1] >> 1;
    m.m[1][1] = (*sc << 16) >> 17;
    m.m[2][1] = 0;
    m.m[0][2] = 0;
    m.m[1][2] = 0;
    m.m[2][2] = 0x1000;
    obj.sheet = D_8007C8C0[0x9A].obj;
    p -= func_80026B20((func_80026B20_Obj*)&obj, &m, (func_80026B20_Prim*)p);

    m.t[1] = 0x22 - D_80081258[3];
    i = 0x6E3 - (gs[2] * 0x28000) / 360000;
    sc2 = &D_8006FE08[i & 0xFFF];
    m.m[0][0] = (*sc2 << 16) >> 17;
    m.m[1][0] = *sc2 >> 17;
    m.m[2][0] = 0;
    m.m[0][1] = -((s16*)sc2)[1] >> 1;
    m.m[1][1] = (*sc2 << 16) >> 17;
    m.m[2][1] = 0;
    m.m[0][2] = 0;
    m.m[1][2] = 0;
    m.m[2][2] = 0x1000;
    obj.sheet = D_8007C8C0[0x9A].obj;
    p -= func_80026B20((func_80026B20_Obj*)&obj, &m, (func_80026B20_Prim*)p);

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
    m.t[0] = 0x40 - D_80081258[2];
    m.t[1] = 0x22 - D_80081258[3];
    if (gs[0] < 0x14E && !((D_8007755C >> 1) & (gs[0] / 111))) {
        obj.frame = 0;
    } else {
        t = D_8007755C & 0xF;
        if (t >= 8) {
            t = 0x10 - t;
        }
        t <<= 3;
        t += 0x80;
        obj.r = t;
        obj.g = t;
        obj.b = t;
        obj.frame = 1;
    }
    obj.sheet = (void*)D_8007CD88;
    p -= func_80026B20((func_80026B20_Obj*)&obj, &m, (func_80026B20_Prim*)p);

    obj.frame = 1;
    if (D_8007B350[0xBA] != 0) {
        obj.frame = 3;
    }
    if (D_8007B350[0xC9] != 0) {
        obj.frame = 2;
    }
    if (gs[1] < 0x14E && D_8007755C % 8 >= gs[1] / 42) {
        obj.r = 0x80;
        obj.g = 0x80;
        obj.b = 0x80;
        obj.frame = 0;
    } else {
        t = D_8007755C & 0xF;
        if (t >= 8) {
            t = 0x10 - t;
        }
        t <<= 3;
        t += 0x80;
        obj.r = t;
        obj.g = t;
        obj.b = t;
    }
    obj.sheet = D_8007C8C0[0x9C].obj;
    p -= func_80026B20((func_80026B20_Obj*)&obj, &m, (func_80026B20_Prim*)p);

    obj.r = 0x80;
    obj.g = 0x80;
    obj.b = 0x80;
    obj.frame = 0;
    obj.sheet = D_8007C8C0[0x96].obj;
    p -= func_80026B20((func_80026B20_Obj*)&obj, &m, (func_80026B20_Prim*)p);

    obj.frame = 1;
    obj.sheet = D_8007C8C0[0x96].obj;
    p -= func_80026B20((func_80026B20_Obj*)&obj, &m, (func_80026B20_Prim*)p);

    D_80077BA4 = saved;
    if (p == node + size - 0x28) {
        func_8001EA44(node);
        return;
    }
    func_8001EBF8(func_8001E628(node, p));
}
