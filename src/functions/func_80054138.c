// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "frame.h"
#include "heap.h"

// Draws the sheet 115 panel for the script step D_8007778C with the two
// counters D_8007D2B0 and D_80080F28 (func_80053F80).
void func_80054138(Entity* ent) {
    D_800278E0_Sprite obj;
    MATRIX m;
    u8* node;
    u8* p;
    s32 size = 0x7D0;

    node = HeapAllocTop(size);
    p = node + size - sizeof(POLY_FT4);
    if (node == NULL) {
        return;
    }
    obj.unk4 = 0x100;
    obj.unkC = 4;
    m.m[0][0] = 0x1000;
    m.m[1][1] = 0x1000;
    m.m[2][2] = 0x1000;
    obj.unk8.c.r = 0x80;
    obj.unk8.c.g = 0x80;
    obj.unk8.c.b = 0x80;
    obj.unkD = 0;
    m.m[1][0] = 0;
    m.m[2][0] = 0;
    m.m[0][1] = 0;
    m.m[2][1] = 0;
    m.m[0][2] = 0;
    m.m[1][2] = 0;
    m.t[0] = 0x23 - D_80081258.unk4;
    m.t[1] = 0xCD - D_80081258.unk6;
    obj.unk18 = D_8007C8C0[115].obj;
    if (D_80077A50 == 0) {
        if (D_8007778C < 5) {
            obj.unkD = 0x13;
        } else {
            obj.unkD = 0x12;
        }
        if (D_8007778C < 9) {
            m.t[0] = 0xBB - D_80081258.unk4;
            m.t[1] = 0x4C - D_80081258.unk6;
            p -= func_80026B20(&obj, &m, (POLY_FT4*)p);
        }
    }
    obj.unkD = 0x11;
    m.t[0] = 0xCB - D_80081258.unk4;
    m.t[1] = 0xBF - D_80081258.unk6;
    p -= func_80026B20(&obj, &m, (POLY_FT4*)p);
    m.t[0] = 0xB2 - D_80081258.unk4;
    p -= func_80026B20(&obj, &m, (POLY_FT4*)p);
    m.t[0] = 0x4C - D_80081258.unk4;
    m.t[1] = 0xAC - D_80081258.unk6;
    p -= func_80026B20(&obj, &m, (POLY_FT4*)p);
    obj.unkD = 0x10;
    m.t[0] = 0x33 - D_80081258.unk4;
    p -= func_80026B20(&obj, &m, (POLY_FT4*)p);
    p -= 0xC;
    p -= func_80053F80(0x40, 0xA2, D_8007D2B0, p);
    p -= func_80053F80(0xBF, 0xB5, D_80080F28, p);
    p += 0xC;
    obj.unkD = D_8007B350.vars.language;
    m.t[0] = 0x72 - D_80081258.unk4;
    m.t[1] = 0x85 - D_80081258.unk6;
    p -= func_80026B20(&obj, &m, (POLY_FT4*)p);
    if ((g_LogicFrameCount & 8) && D_8007778C < 9 && D_80077A50 == 0) {
        if (D_8007778C < 5) {
            obj.unkD = D_8007B350.vars.language + 10;
        } else {
            obj.unkD = D_8007B350.vars.language + 5;
        }
        m.t[0] = 0xEF - D_80081258.unk4;
        m.t[1] = 0x8B - D_80081258.unk6;
        p -= func_80026B20(&obj, &m, (POLY_FT4*)p);
    }
    if (p == node + size - sizeof(POLY_FT4)) {
        HeapFree(node);
        return;
    }
    HeapFreeDeferred(HeapShrinkFront(node, p));
}
