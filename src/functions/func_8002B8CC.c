// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Becomes ABS_EXPR, which GCC emits as one abssi2 insn: its bgez keeps a nop
// delay slot that the if/negate form would fill.
#define FUNC_8002B8CC_ABS(x) ((x) >= 0 ? (x) : -(x))

void func_8002B8CC(ScriptCtx* ctx) {
    s32 pos[4];
    s32 base[4];
    s32 delta[4];
    EntityData* state;
    Entity* obj;
    EntityData* objData;
    func_8004C8F0_Obj* out;
    EntityData* other;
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

    state = ctx->unk44->data;
    obj = state->unk3D4;
    objData = obj->data;
    out = state->unk3E4;
    other = state->unk3D0->data;
    if (objData->unk190.unk0 & 0x1000) {
        func_8002C65C(ctx);
        return;
    }
    if (((objData->unk190.unk0 & 0xC0000) &&
         !(objData->unk190.unk4 & 0xC0000)) ||
        ((objData->unk2CC.unk8.word & 0x20002) == 2) ||
        ((objData->unk2CC.unk8.half[0] & 1) &&
         !(objData->unk2CC.unk8.half[1] & 1)) ||
        ((objData->unk190.unk0 & 0x40000000) &&
         !(objData->unk190.unk4 & 0x40000000))) {
        v = state->unk160;
        n = FUNC_8002B8CC_ABS(v) >> 1;
        if (n > 30) {
            if (n > 200) {
                n = 200;
            }
            func_80022644(&obj->unk18.t[0], -n * 2, 0);
            objData->unk190.unk0 |= 0x10;
            n = 200;
            if (D_8007B350.vars.unk12C > 8) {
                n = 0;
            }
            if (func_8002A0A8(objData, -n) == 0) {
                func_8001DA34(0, 8, 0xFF);
                func_8001DA70(0, 0xF, 0x96);
                for (n = objData->unkC; n != 0; n--) {
                    func_80028F50(obj, 0x25, 7);
                }
            } else {
                func_8001DA34(0, 8, 0xA0);
                func_8001DA70(0, 0xF, 0x82);
            }
        }
        state->unk160 = (state->unk160 >> 1) - state->unk160;
    } else if (objData->unk190.unk0 & 0xC0000) {
        v = state->unk160;
        if (FUNC_8002B8CC_ABS(v) > 32) {
            state->unk160 = 0;
        }
    }
    base[0] = func_8002AA9C(&other->unk2CC, &objData->unk190.unk12C);
    base[1] = objData->unk190.unk130 - out->unk4[1];
    D_8007B350.vars.unkEC = func_80022870(base[0], base[1]);
    pos[0] = base[0];
    pos[1] = base[1];
    angle = -func_800228AC(base[0] >> 9, base[1] >> 9) + 0x800;
    f = objData->unk190.unk3A;
    if (!(f & 2) && (D_8007B350.vars.unk2E8 != 0 || !(f & 1))) {
        d = D_8007B350.vars.unkEC >> 12;
        push = 0;
        if (d < 3000) {
            push = (3000 - d) >> 1;
        } else if (D_8007B350.vars.unkEC > 0xCB2000) {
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
            if ((delta[0] < 0 && (objData->unk2CC.unk8.half[0] & 2)) ||
                (delta[0] > 0 && (objData->unk2CC.unk8.half[0] & 1))) {
                delta[1] = 0;
            }
            if (delta[1] < 0 && (objData->unk190.unk0 & 0x200000)) {
                delta[0] = 0;
            }
            pos[0] += delta[0];
            pos[1] -= delta[1];
        }
    }
    dir = D_8007C788[0].unk0;
    if (dir & 0xF) {
        held = ctx->unk8[5] & 0xF;
        if (held & dir) {
            if (ctx->unk8[5] != (dir & 0xF)) {
                ctx->unk8[7] = 0;
                ctx->unk8[6] = 0;
            } else if (++ctx->unk8[7] >= 16) {
                if (ctx->unk8[5] == 4) {
                    other->unk180 = 1;
                } else if (ctx->unk8[5] == 8) {
                    other->unk180 = 1;
                }
            }
        } else {
            ctx->unk8[7] = 0;
            other->unk180 = 0;
            if (ctx->unk8[6] >= 2) {
                if (angle <= 0 && (D_8007C788[0].unk0 & 4)) {
                    other->unk180 = 1;
                }
                if (angle >= 0 && (D_8007C788[0].unk0 & 8)) {
                    other->unk180 = 1;
                }
            }
        }
        ctx->unk8[5] = D_8007C788[0].unk0 & 0xF;
        state->unk168 = 0x200;
        state->unk16C = 0x40;
        if (other->unk180 == 0) {
            if (other->unk190.unk45 == -1) {
                state->unk170 = D_8006E4E4[D_8007C788[0].unk0 & 0xF];
            } else {
                state->unk170 = D_8006E504[D_8007C788[0].unk0 & 0xF];
            }
            if (ctx->unk8[6] >= 3 && ctx->unk8[7] < 8) {
                state->unk168 = 0x100;
                state->unk16C = 0x20;
            }
        }
        if (ctx->unk8[7] >= 21) {
            state->unk168 = 0x100;
            state->unk16C = 0x20;
            state->unk160 = (state->unk160 * 0xED4) >> 12;
        }
    } else {
        other->unk180 = 0;
        state->unk168 = 0x100;
        state->unk16C = 0x20;
        if (ctx->unk8[5] != 0) {
            state->unk170 = angle;
            ctx->unk8[5] = 0;
            ctx->unk8[6] = 0;
        } else {
            ctx->unk8[6]++;
        }
        state->unk160 = (state->unk160 * 0xF38) >> 12;
    }
    target = state->unk170;
    ctx->unk8[10] += 0x100;
    target += D_8006FE08[ctx->unk8[10] & 0xFFF] >> 24;
    f = objData->unk190.unk3A;
    if (f & 2) {
        k = 0x100;
    } else {
        if (f & 1) {
            if (D_8007B350.vars.unk2E8 != 0) {
                goto block;
            }
            k = 0x100;
        } else {
            k = 0x96;
            if (D_8007B350.vars.unk2E8 != 0) {
            block:
                k = 0x96;
                if (!(objData->unk190.unk3A & 0x20)) {
                    k = 0x80;
                }
            }
        }
    }
    m = 0x100 - k;
    r1 = (state->unk168 * m) >> 8;
    r2 = (state->unk16C * m) >> 8;
    state->unk164 = angle;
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
    angle -= state->unk160;
    if (angle < -r2) {
        angle = -r2;
    } else if (angle > r2) {
        angle = r2;
    }
    state->unk160 += angle;
    t = D_8006FE08[state->unk160 & 0xFFF];
    cos = t >> 16;
    sin = (s16)t;
    delta[0] = func_80024300(pos[0], sin, 12) - func_80024300(pos[1], cos, 12) -
               base[0];
    delta[1] = func_80024300(pos[0], cos, 12) + func_80024300(pos[1], sin, 12) -
               base[1];
    if ((delta[0] < 0 && (objData->unk190.unk0 & 0x400000)) ||
        (delta[0] > 0 && (objData->unk190.unk0 & 0x800000))) {
        objData->unk190.unk4C[0].unk0 = 0;
        objData->unk190.unk4C[0].unk4 = 0;
    } else {
        objData->unk190.unk4C[0].unk4 = objData->unk190.unk4C[0].unk0 =
            delta[0];
    }
    if ((delta[1] < 0 && (objData->unk190.unk0 & 0x1000000)) ||
        (delta[1] > 0 && (objData->unk190.unk0 & 0x2000000))) {
        objData->unk190.unk4C[1].unk0 = 0;
        objData->unk190.unk4C[1].unk4 = 0;
    } else {
        objData->unk190.unk4C[1].unk4 = objData->unk190.unk4C[1].unk0 =
            delta[1];
    }
    out->unk10 = objData->unk190.unk4C[0].unk0;
    out->unk14 = objData->unk190.unk4C[1].unk0;
    out->unk18 = objData->unk2CC.unk34 & 0xFFF;
}
