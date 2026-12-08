// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "frame.h"
#include "path.h"

void func_8002AC5C(ScriptCtx* ctx) {
    s32 vec[9];
    s32 target[3];
    s32 a[3];
    s32 b[3];
    Entity* ent;
    EntityData* obj;
    func_8004C8F0_Obj* trail;
    EntityData* holder;
    Entity* otherEnt;
    EntityData* other;
    func_8004C8F0_Point* pt;
    s32 i;
    s32 level;
    s32 delta;
    s32 turn;
    s32 limit;
    s32 angle;
    // One scratch for the random table index and the scaled distances: the
    // ROM keeps both in one register.
    s32 tmp;
    s32 radius;
    s32 step;
    s32 range;
    s32 d;
    s32 goal;
    s32 cur;
    s32 sound;

    D_8007B350.vars.unk4E0 = 0xF;
    ent = ctx->unk44;
    if (ent == NULL || (trail = (obj = ent->data)->unk3E4) == NULL ||
        obj->parent == NULL) {
        D_80077558++;
        return;
    }
    holder = obj->parent->data;
    for (i = 0; i < 8; i++) {
        if (holder->unk334[i].unk0 == 9) {
            trail->unk4[0] = holder->unk334[i].unk4[0];
            trail->unk4[1] = holder->unk334[i].unk4[1];
            trail->unk4[2] = holder->unk334[i].unk4[2];
            break;
        }
    }
    if (D_8007B350.vars.unk2E8 != 0) {
        trail->unk2 = 0x2E;
    } else {
        trail->unk2 = 0x1E;
    }
    otherEnt = obj->held;
    other = NULL;
    if (otherEnt != NULL) {
        other = otherEnt->data;
        vec[0] =
            otherEnt->matrix.t[0] - func_8001F7EC(other->props.unk48 << 12) +
            (other->props.unk48 << 11);
        vec[1] =
            otherEnt->matrix.t[1] - func_8001F7EC(other->props.height << 12);
        vec[2] =
            otherEnt->matrix.t[2] - func_8001F7EC(other->props.unk48 << 12) +
            (other->props.unk48 << 11);
        if (D_8007B350.vars.unk2E8 && !(other->props.unk3A & 0x30)) {
            func_8004CEF8(trail, 1, 0x80, vec);
        } else {
            trail->unk2 = 0x1E;
            if (!(g_LogicFrameCount & 3)) {
                func_8004CEF8(trail, 6, 0x80, vec);
            }
        }
        if (other->props.unk3A & 0x10) {
            level = func_80052258(-1);
            trail->unk2 = 0x3A;
        } else {
            PathStateCopy(&holder->pathState, &obj->pathState);
            level = func_80052258(-2);
        }
        if ((other->unk4.half[0] & 0x11) || (other->props.unk3A & 4) ||
            other->props.flags < 0) {
            func_8002C65C(ctx);
            otherEnt = NULL;
            other = NULL;
        }
    } else {
        holder->unk160[8] = 1;
        PathStateCopy(&holder->pathState, &obj->pathState);
        level = func_80052258(-2);
    }
    if ((level <= 0 || ctx->unk8[4] >= 3) && !(func_8001F7B4() & 3)) {
        vec[0] = trail->unk4[0];
        vec[1] = trail->unk4[1];
        vec[2] = trail->unk4[2];
        func_80050F60(vec, 0x32, 0x80);
        if (level <= 0 && !(g_LogicFrameCount & 3)) {
            sound = func_80034860(ctx);
            func_8004F5F4(1, sound, func_80034920(&obj->unkF8), 1);
        }
    }
    if (level <= 0 && ctx->unk8[4] < 3) {
        ctx->unk8[4] = 3;
    }
    if (ctx->unk8[4] >= 3) {
        ctx->unk8[9] = 0;
    }
    if (holder->props.unk45 == -1) {
        delta = D_8006E4E4[D_8007C788[0].unk0 & 0xF] - ctx->unk8[8];
    } else {
        delta = D_8006E504[D_8007C788[0].unk0 & 0xF] - ctx->unk8[8];
    }
    turn = 0x100;
    limit = 0x40;
    if (delta < -turn) {
        delta = -turn;
    } else if (delta > turn) {
        delta = turn;
    }
    delta -= ctx->unk8[9];
    if (delta < -limit) {
        delta = -limit;
    } else if (delta > limit) {
        delta = limit;
    }
    ctx->unk8[9] += delta;
    ctx->unk8[8] += ctx->unk8[9];
    angle = (func_8001F7B4() & 0xFF) - 0x80;
    angle += ctx->unk8[8];
    angle &= 0xFFF;
    radius = obj->props.unk8;
    radius >>= 12;
    radius += func_8001F7B4() & 0x3F;
    vec[6] = (D_8006FE08_HI(angle) * radius) >> 12;
    vec[7] = -((s16)D_8006FE08[angle] * radius) >> 12;
    vec[8] = func_8001F820(-0x20, 0x20);
    vec[0] = trail->unk4[0];
    vec[1] = trail->unk4[1];
    vec[2] = trail->unk4[2];
    vec[3] = vec[7] << 11;
    vec[4] = vec[6] << 11;
    vec[5] = func_8001F820(-0x10, 0x10) << 12;
    vec[6] <<= 12;
    vec[7] <<= 12;
    vec[8] <<= 12;
    func_8004C4DC(trail, vec);
    level = (level >> 3) + 0x40;
    switch (ctx->unk8[4]) {
    case 0:
        ctx->unk8[4] = 1;
        ctx->unk8[11] = level;
        trail->unk18 = 0x7FFF;
        break;
    case 1:
    case 2:
        ctx->unk8[11] += ctx->unk8[12];
        if (ctx->unk8[11] < level - 0x20) {
            ctx->unk8[11] = level - 0x20;
            if (ctx->unk8[12] < 0) {
                ctx->unk8[12] = -ctx->unk8[12];
            }
        } else if (ctx->unk8[11] > level + 0x20) {
            ctx->unk8[11] = level + 0x20;
            if (ctx->unk8[12] > 0) {
                ctx->unk8[12] = -ctx->unk8[12];
            }
        }
        break;
    case 3:
    case 4:
        ctx->unk8[11] -= 0x10;
        if (ctx->unk8[11] < 0) {
            ctx->unk8[4] = 4;
            ctx->unk8[11] = 0;
        }
        break;
    }
    if (ctx->unk8[4] < 4) {
        func_8004C8F0(trail, ctx->unk8[11]);
        obj->unk400 = func_8004C8C0;
        func_8002B76C(ctx);
    }
    trail->unk18 = 0x7FFF;
    if (ctx->unk8[4] >= 3 || other == NULL) {
        return;
    }
    if (other->props.unk3A & 0x10) {
        func_8002C1A8(ctx, ent, otherEnt);
    } else {
        func_8002B8CC(ctx);
    }
    if (D_8007B350.vars.unkEC > 0x1770000 && ctx->unk8[4] < 4) {
        ctx->unk8[4] = 3;
    }
    step = 0x28000;
    target[0] = other->props.unk12C;
    range = 0xC8000;
    target[1] = other->props.unk130;
    target[2] = other->props.unk134;
    for (i = 0; i < trail->unk1; i++) {
        pt = &trail->unk1C[(trail->unk0 + trail->unk1 - i) & 0x1F];
        if (!(pt->unk0 & 2)) {
            pt->unk0 |= 2;
            a[0] = 0;
            a[2] = pt->unk1C[2];
            func_80022780(a, pt->unk40.angle + 0x400);
            b[0] = pt->unk1C[0];
            b[2] = 0;
            func_80022780(b, pt->unk40.angle);
            pt->unk1C[0] = b[0] + a[0];
            pt->unk1C[2] = b[2] + a[2];
        }
        if (i == 12) {
            pt->unk4[0] = target[0];
            pt->unk4[1] = target[1];
            pt->unk4[2] = target[2];
            step = 0;
            range = 0;
        } else if (i == 13) {
            tmp = (func_8001F7B4() << 6) & 0xFC0;
            pt->unk1C[0] = D_8006FE08_HI(tmp) * 400;
            radius = ((s16)D_8006FE08[tmp] * 25) >> 8;
            tmp = (func_8001F7B4() << 6) & 0xFC0;
            pt->unk1C[1] = radius * D_8006FE08_HI(tmp);
            pt->unk1C[2] = radius * (s16)D_8006FE08[tmp];
            pt->unk4[0] = target[0];
            pt->unk4[1] = target[1];
            pt->unk4[2] = target[2];
            range = 0x3E8000;
        } else if (i >= 14) {
            step = 0x28000;
        } else if (i >= 8) {
            step = 0xC8000;
            goal = target[0];
            cur = pt->unk4[0];
            d = goal - cur;
            if (d < 0) {
                d = cur - goal;
            }
            tmp = d >> 1;
            if (tmp > step) {
                step = tmp;
            }
            goal = target[1];
            cur = pt->unk4[1];
            d = goal - cur;
            if (d < 0) {
                d = cur - goal;
            }
            tmp = d >> 1;
            if (tmp > step) {
                step = tmp;
            }
            goal = target[2];
            cur = pt->unk4[2];
            d = goal - cur;
            if (d < 0) {
                d = cur - goal;
            }
            tmp = d >> 1;
            if (tmp > step) {
                step = tmp;
            }
            range = 0x190000;
            goal = target[0];
            cur = pt->unk4[0];
            d = goal - cur;
            if (d < 0) {
                d = cur - goal;
            }
            tmp = d >> 2;
            if (tmp > range) {
                range = tmp;
            }
            goal = target[1];
            cur = pt->unk4[1];
            d = goal - cur;
            if (d < 0) {
                d = cur - goal;
            }
            tmp = d >> 2;
            if (tmp > range) {
                range = tmp;
            }
            goal = target[2];
            cur = pt->unk4[2];
            d = goal - cur;
            if (d < 0) {
                d = cur - goal;
            }
            tmp = d >> 2;
            if (tmp > range) {
                range = tmp;
            }
        } else {
            step += 0x14000;
            range += 0x1E000;
        }
        if (pt->unk4[0] < target[0]) {
            pt->unk1C[0] += step;
        } else {
            pt->unk1C[0] -= step;
        }
        if (pt->unk4[1] < target[1]) {
            pt->unk1C[1] += step;
        } else {
            pt->unk1C[1] -= step;
        }
        if (pt->unk4[2] < target[2]) {
            pt->unk1C[2] += step;
        } else {
            pt->unk1C[2] -= step;
        }
        if (pt->unk1C[0] > range) {
            pt->unk1C[0] = range;
        } else if (pt->unk1C[0] < -range) {
            pt->unk1C[0] = -range;
        }
        if (pt->unk1C[1] > range) {
            pt->unk1C[1] = range;
        } else if (pt->unk1C[1] < -range) {
            pt->unk1C[1] = -range;
        }
        if (pt->unk1C[2] > range) {
            pt->unk1C[2] = range;
        } else if (pt->unk1C[2] < -range) {
            pt->unk1C[2] = -range;
        }
    }
}
