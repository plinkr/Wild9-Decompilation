// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Becomes ABS_EXPR, which GCC emits as one abssi2 insn: its bgez keeps a nop
// delay slot that the if/negate form would fill.
#define FUNC_8002B8CC_ABS(x) ((x) >= 0 ? (x) : -(x))

typedef struct {
    s16 sin;
    s8 cosLo;
    s8 cosHi;
} func_8002B8CC_Trig;

void func_8002B8CC(void* arg0) {
    s32 pos[4];
    s32 base[4];
    s32 delta[4];
    void* state;
    void* obj;
    void* objData;
    void* out;
    void* other;
    s32 v;
    s32 n;
    s32 push;
    s32 dir;
    s32 held;
    s32 d;
    s32 angle;
    s32 target;
    s32 k;
    s32 m;
    s32 r1;
    s32 r2;
    s32 t;
    s32 cos;
    s32 sin;
    u16 f;

    state = M2C_FIELD(M2C_FIELD(arg0, void**, 0x44), void**, 0x10);
    obj = M2C_FIELD(state, void**, 0x3D4);
    objData = M2C_FIELD(obj, void**, 0x10);
    out = M2C_FIELD(state, void**, 0x3E4);
    other = M2C_FIELD(M2C_FIELD(state, void**, 0x3D0), void**, 0x10);
    if (M2C_FIELD(objData, s32*, 0x190) & 0x1000) {
        func_8002C65C(arg0);
        return;
    }
    if (((M2C_FIELD(objData, s32*, 0x190) & 0xC0000) &&
         !(M2C_FIELD(objData, s32*, 0x194) & 0xC0000)) ||
        ((M2C_FIELD(objData, s32*, 0x2D4) & 0x20002) == 2) ||
        ((M2C_FIELD(objData, u16*, 0x2D4) & 1) &&
         !(M2C_FIELD(objData, u16*, 0x2D6) & 1)) ||
        ((M2C_FIELD(objData, s32*, 0x190) & 0x40000000) &&
         !(M2C_FIELD(objData, s32*, 0x194) & 0x40000000))) {
        v = M2C_FIELD(state, s32*, 0x160);
        n = FUNC_8002B8CC_ABS(v) >> 1;
        if (n > 30) {
            if (n > 200) {
                n = 200;
            }
            func_80022644((s32*)((u8*)obj + 0x2C), -n * 2, 0);
            M2C_FIELD(objData, s32*, 0x190) |= 0x10;
            n = 200;
            if (D_8007B47C > 8) {
                n = 0;
            }
            if (func_8002A0A8(objData, -n) == 0) {
                func_8001DA34(0, 8, 0xFF);
                func_8001DA70(0, 0xF, 0x96);
                for (n = M2C_FIELD(objData, u8*, 0xC); n != 0; n--) {
                    func_80028F50(obj, 0x25, 7);
                }
            } else {
                func_8001DA34(0, 8, 0xA0);
                func_8001DA70(0, 0xF, 0x82);
            }
        }
        M2C_FIELD(state, s32*, 0x160) = (M2C_FIELD(state, s32*, 0x160) >> 1) -
                                        M2C_FIELD(state, s32*, 0x160);
    } else if (M2C_FIELD(objData, s32*, 0x190) & 0xC0000) {
        v = M2C_FIELD(state, s32*, 0x160);
        if (FUNC_8002B8CC_ABS(v) > 32) {
            M2C_FIELD(state, s32*, 0x160) = 0;
        }
    }
    base[0] = func_8002AA9C((u8*)other + 0x2CC, (u8*)objData + 0x2BC);
    base[1] = M2C_FIELD(objData, s32*, 0x2C0) - M2C_FIELD(out, s32*, 8);
    D_8007B350[0xEC / 4] = func_80022870(base[0], base[1]);
    pos[0] = base[0];
    pos[1] = base[1];
    angle = -func_800228AC(base[0] >> 9, base[1] >> 9) + 0x800;
    f = M2C_FIELD(objData, u16*, 0x1CA);
    if (!(f & 2) && (D_8007B350[0x2E8 / 4] != 0 || !(f & 1))) {
        d = D_8007B350[0xEC / 4] >> 12;
        push = 0;
        if (d < 3000) {
            push = (3000 - d) >> 1;
        } else if (D_8007B350[0xEC / 4] > 0xCB2000) {
            push = (0xCB2 - d) >> 1;
        }
        if (push > 250) {
            push = 250;
        }
        if (push < -250) {
            push = -250;
        }
        if (push != 0) {
            t = D_8006FE08[angle & 0xFFF];
            cos = t >> 16;
            sin = (s16)t;
            delta[0] = push * cos;
            delta[1] = push * sin;
            if ((delta[0] < 0 && (M2C_FIELD(objData, u16*, 0x2D4) & 2)) ||
                (delta[0] > 0 && (M2C_FIELD(objData, u16*, 0x2D4) & 1))) {
                delta[1] = 0;
            }
            if (delta[1] < 0 && (M2C_FIELD(objData, s32*, 0x190) & 0x200000)) {
                delta[0] = 0;
            }
            pos[0] += delta[0];
            pos[1] -= delta[1];
        }
    }
    dir = D_8007C788[0];
    if (dir & 0xF) {
        held = M2C_FIELD(arg0, s32*, 0x1C) & 0xF;
        if (held & dir) {
            if (M2C_FIELD(arg0, s32*, 0x1C) != (dir & 0xF)) {
                M2C_FIELD(arg0, s32*, 0x24) = 0;
                M2C_FIELD(arg0, s32*, 0x20) = 0;
            } else if (++M2C_FIELD(arg0, s32*, 0x24) >= 16) {
                if (M2C_FIELD(arg0, s32*, 0x1C) == 4) {
                    M2C_FIELD(other, s32*, 0x180) = 1;
                } else if (M2C_FIELD(arg0, s32*, 0x1C) == 8) {
                    M2C_FIELD(other, s32*, 0x180) = 1;
                }
            }
        } else {
            M2C_FIELD(arg0, s32*, 0x24) = 0;
            M2C_FIELD(other, s32*, 0x180) = 0;
            if (M2C_FIELD(arg0, s32*, 0x20) >= 2) {
                if (angle <= 0 && (D_8007C788[0] & 4)) {
                    M2C_FIELD(other, s32*, 0x180) = 1;
                }
                if (angle >= 0 && (D_8007C788[0] & 8)) {
                    M2C_FIELD(other, s32*, 0x180) = 1;
                }
            }
        }
        M2C_FIELD(arg0, s32*, 0x1C) = D_8007C788[0] & 0xF;
        M2C_FIELD(state, s32*, 0x168) = 0x200;
        M2C_FIELD(state, s32*, 0x16C) = 0x40;
        if (M2C_FIELD(other, s32*, 0x180) == 0) {
            if (M2C_FIELD(other, s8*, 0x1D5) == -1) {
                M2C_FIELD(state, s32*, 0x170) = D_8006E4E4[D_8007C788[0] & 0xF];
            } else {
                M2C_FIELD(state, s32*, 0x170) = D_8006E504[D_8007C788[0] & 0xF];
            }
            if (M2C_FIELD(arg0, s32*, 0x20) >= 3 &&
                M2C_FIELD(arg0, s32*, 0x24) < 8) {
                M2C_FIELD(state, s32*, 0x168) = 0x100;
                M2C_FIELD(state, s32*, 0x16C) = 0x20;
            }
        }
        if (M2C_FIELD(arg0, s32*, 0x24) >= 21) {
            M2C_FIELD(state, s32*, 0x168) = 0x100;
            M2C_FIELD(state, s32*, 0x16C) = 0x20;
            M2C_FIELD(state, s32*, 0x160) =
                (M2C_FIELD(state, s32*, 0x160) * 0xED4) >> 12;
        }
    } else {
        M2C_FIELD(other, s32*, 0x180) = 0;
        M2C_FIELD(state, s32*, 0x168) = 0x100;
        M2C_FIELD(state, s32*, 0x16C) = 0x20;
        if (M2C_FIELD(arg0, s32*, 0x1C) != 0) {
            M2C_FIELD(state, s32*, 0x170) = angle;
            M2C_FIELD(arg0, s32*, 0x1C) = 0;
            M2C_FIELD(arg0, s32*, 0x20) = 0;
        } else {
            M2C_FIELD(arg0, s32*, 0x20)++;
        }
        M2C_FIELD(state, s32*, 0x160) =
            (M2C_FIELD(state, s32*, 0x160) * 0xF38) >> 12;
    }
    target = M2C_FIELD(state, s32*, 0x170);
    M2C_FIELD(arg0, s32*, 0x30) += 0x100;
    target +=
        ((func_8002B8CC_Trig*)D_8006FE08)[M2C_FIELD(arg0, s32*, 0x30) & 0xFFF]
            .cosHi;
    f = M2C_FIELD(objData, u16*, 0x1CA);
    if (f & 2) {
        k = 0x100;
    } else {
        if (f & 1) {
            if (D_8007B638[0] != 0) {
                goto block;
            }
            k = 0x100;
        } else {
            k = 0x96;
            if (D_8007B638[0] != 0) {
            block:
                k = 0x96;
                if (!(M2C_FIELD(objData, u16*, 0x1CA) & 0x20)) {
                    k = 0x80;
                }
            }
        }
    }
    m = 0x100 - k;
    r1 = (M2C_FIELD(state, s32*, 0x168) * m) >> 8;
    r2 = (M2C_FIELD(state, s32*, 0x16C) * m) >> 8;
    M2C_FIELD(state, s32*, 0x164) = angle;
    v = angle;
    if (v < 0) {
        v = -v;
    }
    angle = target - angle;
    if (v > 0x51C) {
        angle &= 0xFFF;
        if (angle > 0x800) {
            angle -= 0x1000;
        }
    }
    if (angle < -r1) {
        angle = -r1;
    } else if (angle > r1) {
        angle = r1;
    }
    angle -= M2C_FIELD(state, s32*, 0x160);
    if (angle < -r2) {
        angle = -r2;
    } else if (angle > r2) {
        angle = r2;
    }
    M2C_FIELD(state, s32*, 0x160) += angle;
    t = D_8006FE08[M2C_FIELD(state, s32*, 0x160) & 0xFFF];
    cos = t >> 16;
    sin = (s16)t;
    delta[0] = func_80024300(pos[0], sin, 12) - func_80024300(pos[1], cos, 12) -
               base[0];
    delta[1] = func_80024300(pos[0], cos, 12) + func_80024300(pos[1], sin, 12) -
               base[1];
    if ((delta[0] < 0 && (M2C_FIELD(objData, s32*, 0x190) & 0x400000)) ||
        (delta[0] > 0 && (M2C_FIELD(objData, s32*, 0x190) & 0x800000))) {
        M2C_FIELD(objData, s32*, 0x1DC) = 0;
        M2C_FIELD(objData, s32*, 0x1E0) = 0;
    } else {
        M2C_FIELD(objData, s32*, 0x1E0) = M2C_FIELD(objData, s32*, 0x1DC) =
            delta[0];
    }
    if ((delta[1] < 0 && (M2C_FIELD(objData, s32*, 0x190) & 0x1000000)) ||
        (delta[1] > 0 && (M2C_FIELD(objData, s32*, 0x190) & 0x2000000))) {
        M2C_FIELD(objData, s32*, 0x1FC) = 0;
        M2C_FIELD(objData, s32*, 0x200) = 0;
    } else {
        M2C_FIELD(objData, s32*, 0x200) = M2C_FIELD(objData, s32*, 0x1FC) =
            delta[1];
    }
    M2C_FIELD(out, s32*, 0x10) = M2C_FIELD(objData, s32*, 0x1DC);
    M2C_FIELD(out, s32*, 0x14) = M2C_FIELD(objData, s32*, 0x1FC);
    M2C_FIELD(out, s32*, 0x18) = M2C_FIELD(objData, u16*, 0x300) & 0xFFF;
}
