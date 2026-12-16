// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "actor.h"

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
    obj = state->held;
    objData = obj->data;
    out = state->unk3E4;
    other = state->parent->data;
    if (objData->props.flags & 0x1000) {
        func_8002C65C(ctx);
        return;
    }
    if (((objData->props.flags & 0xC0000) &&
         !(objData->props.unk4 & 0xC0000)) ||
        ((objData->pathState.flags.word & 0x20002) == 2) ||
        ((objData->pathState.flags.half[0] & 1) &&
         !(objData->pathState.flags.half[1] & 1)) ||
        ((objData->props.flags & 0x40000000) &&
         !(objData->props.unk4 & 0x40000000))) {
        v = state->unk160[0];
        n = ABS(v) >> 1;
        if (n > 30) {
            if (n > 200) {
                n = 200;
            }
            CameraShakeRequest(&obj->matrix.t[0], -n * 2, 0);
            objData->props.flags |= 0x10;
            n = 200;
            if (D_8007B350.vars.unk12C > 8) {
                n = 0;
            }
            if (func_8002A0A8(objData, -n) == 0) {
                func_8001DA34(0, 8, 0xFF);
                func_8001DA70(0, 0xF, 0x96);
                for (n = objData->unkC; n != 0; n--) {
                    ActorCreateAtParent(obj, 0x25, 7);
                }
            } else {
                func_8001DA34(0, 8, 0xA0);
                func_8001DA70(0, 0xF, 0x82);
            }
        }
        state->unk160[0] = (state->unk160[0] >> 1) - state->unk160[0];
    } else if (objData->props.flags & 0xC0000) {
        v = state->unk160[0];
        if (ABS(v) > 32) {
            state->unk160[0] = 0;
        }
    }
    base[0] = func_8002AA9C(&other->pathState, &objData->props.unk12C);
    base[1] = objData->props.unk130 - out->unk4[1];
    D_8007B350.vars.unkEC = ApproxDist2d(base[0], base[1]);
    pos[0] = base[0];
    pos[1] = base[1];
    angle = -Atan2(base[0] >> 9, base[1] >> 9) + 0x800;
    f = objData->props.unk3A;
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
            if ((delta[0] < 0 && (objData->pathState.flags.half[0] & 2)) ||
                (delta[0] > 0 && (objData->pathState.flags.half[0] & 1))) {
                delta[1] = 0;
            }
            if (delta[1] < 0 && (objData->props.flags & 0x200000)) {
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
                    other->unk160[8] = 1;
                } else if (ctx->unk8[5] == 8) {
                    other->unk160[8] = 1;
                }
            }
        } else {
            ctx->unk8[7] = 0;
            other->unk160[8] = 0;
            if (ctx->unk8[6] >= 2) {
                if (angle <= 0 && (D_8007C788[0].unk0 & 4)) {
                    other->unk160[8] = 1;
                }
                if (angle >= 0 && (D_8007C788[0].unk0 & 8)) {
                    other->unk160[8] = 1;
                }
            }
        }
        ctx->unk8[5] = D_8007C788[0].unk0 & 0xF;
        state->unk160[2] = 0x200;
        state->unk160[3] = 0x40;
        if (other->unk160[8] == 0) {
            if (other->props.unk45 == -1) {
                state->unk160[4] = D_8006E4E4[D_8007C788[0].unk0 & 0xF];
            } else {
                state->unk160[4] = D_8006E504[D_8007C788[0].unk0 & 0xF];
            }
            if (ctx->unk8[6] >= 3 && ctx->unk8[7] < 8) {
                state->unk160[2] = 0x100;
                state->unk160[3] = 0x20;
            }
        }
        if (ctx->unk8[7] >= 21) {
            state->unk160[2] = 0x100;
            state->unk160[3] = 0x20;
            state->unk160[0] = (state->unk160[0] * 0xED4) >> 12;
        }
    } else {
        other->unk160[8] = 0;
        state->unk160[2] = 0x100;
        state->unk160[3] = 0x20;
        if (ctx->unk8[5] != 0) {
            state->unk160[4] = angle;
            ctx->unk8[5] = 0;
            ctx->unk8[6] = 0;
        } else {
            ctx->unk8[6]++;
        }
        state->unk160[0] = (state->unk160[0] * 0xF38) >> 12;
    }
    target = state->unk160[4];
    ctx->unk8[10] += 0x100;
    target += D_8006FE08[ctx->unk8[10] & 0xFFF] >> 24;
    f = objData->props.unk3A;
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
                if (!(objData->props.unk3A & 0x20)) {
                    k = 0x80;
                }
            }
        }
    }
    m = 0x100 - k;
    r1 = (state->unk160[2] * m) >> 8;
    r2 = (state->unk160[3] * m) >> 8;
    state->unk160[1] = angle;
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
    angle -= state->unk160[0];
    if (angle < -r2) {
        angle = -r2;
    } else if (angle > r2) {
        angle = r2;
    }
    state->unk160[0] += angle;
    t = D_8006FE08[state->unk160[0] & 0xFFF];
    cos = t >> 16;
    sin = (s16)t;
    delta[0] = func_80024300(pos[0], sin, 12) - func_80024300(pos[1], cos, 12) -
               base[0];
    delta[1] = func_80024300(pos[0], cos, 12) + func_80024300(pos[1], sin, 12) -
               base[1];
    if ((delta[0] < 0 && (objData->props.flags & 0x400000)) ||
        (delta[0] > 0 && (objData->props.flags & 0x800000))) {
        objData->props.velocity[0].speed = 0;
        objData->props.velocity[0].targetSpeed = 0;
    } else {
        objData->props.velocity[0].targetSpeed =
            objData->props.velocity[0].speed = delta[0];
    }
    if ((delta[1] < 0 && (objData->props.flags & 0x1000000)) ||
        (delta[1] > 0 && (objData->props.flags & 0x2000000))) {
        objData->props.velocity[1].speed = 0;
        objData->props.velocity[1].targetSpeed = 0;
    } else {
        objData->props.velocity[1].targetSpeed =
            objData->props.velocity[1].speed = delta[1];
    }
    out->unk10 = objData->props.velocity[0].speed;
    out->unk14 = objData->props.velocity[1].speed;
    out->unk18 = objData->pathState.angle & 0xFFF;
}
