// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80038254(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s8 node = func_8003BE8C_inline();
    s32 which = func_8003BE8C_inline();
    u8 mode = func_8003BE8C_inline();
    EntityData* data = ent->data;
    Entity* target;
    Entity* child;
    MATRIX* mtx;
    VECTOR pos;
    VECTOR d;
    s32 i;
    s32 dist;
    s32 pitch;
    s32 yaw;
    s32 sc;
    s32 t;
    s32 back;
    s32 top;
    s32 dx;
    s32 psc;
    s32 ps;
    // One c for both pitch blocks: set twice, its extension is not a
    // birthing insn for sched1, which then computes c before s.
    s32 c;
    s32 qsc;
    s32 qs;
    s32 rsc;
    s32 rs;
    s32 rc;

    target = func_8001BC64(ent, which);
    if (target != NULL) {
        if (node >= 0) {
            child = ent->unk8;
            i = node;
            while (i--) {
                if (child == NULL) {
                    break;
                }
                child = child->next;
            }
            if (child == NULL) {
                D_80077558++;
                return 1;
            }
            mtx = &child->unk18;
            data->unk20 |= 1 << node;
            pos.vx = ent->unk18.t[0] + (mtx->t[0] << 12);
            pos.vy = ent->unk18.t[1] + (mtx->t[1] << 12);
            pos.vz = ent->unk18.t[2] + (mtx->t[2] << 12);
        } else {
            pos.vx = ent->unk18.t[0];
            pos.vy = ent->unk18.t[1];
            pos.vz = ent->unk18.t[2];
            mtx = &ent->unk18;
        }
        switch (mode) {
        case 0:
            d.vx = target->unk18.t[0] - pos.vx;
            d.vy = target->unk18.t[1] - pos.vy;
            d.vz = target->unk18.t[2] - pos.vz;
            dist = func_80022870(d.vx, d.vz);
            pitch = func_800228AC(d.vy >> 12, dist >> 12);
            yaw = func_800228AC(d.vx >> 12, d.vz >> 12);
            if (node >= 0) {
                pitch -= data->unk190.unkBE[0].unk2;
                back = yaw + 0x800;
                yaw = back - data->unk190.unkBE[1].unk2;
                psc = D_8006FE08[pitch & 0xFFF];
                ps = psc >> 16;
                c = (s16)psc;
                mtx->m[0][0] = 0x1000;
                mtx->m[1][0] = 0;
                mtx->m[2][0] = 0;
                mtx->m[0][1] = 0;
                mtx->m[0][2] = 0;
                mtx->m[2][1] = ps;
                mtx->m[1][1] = c;
                mtx->m[2][2] = c;
                mtx->m[1][2] = -ps;
                if (yaw & 0xFFF) {
                    rsc = D_8006FE08[yaw & 0xFFF];
                    rs = rsc >> 16;
                    rc = (s16)rsc;
                    t = mtx->m[0][0];
                    mtx->m[0][0] = (t * rc + mtx->m[2][0] * rs) >> 12;
                    mtx->m[2][0] = (mtx->m[2][0] * rc - t * rs) >> 12;
                    t = mtx->m[0][1];
                    mtx->m[0][1] = (t * rc + mtx->m[2][1] * rs) >> 12;
                    mtx->m[2][1] = (mtx->m[2][1] * rc - t * rs) >> 12;
                    t = mtx->m[0][2];
                    mtx->m[0][2] = (t * rc + mtx->m[2][2] * rs) >> 12;
                    mtx->m[2][2] = (mtx->m[2][2] * rc - t * rs) >> 12;
                }
            } else {
                data->unk190.unkBE[1].unk4 = yaw - 0x400;
                data->unk190.unk0 &= ~0x600;
                data->unk190.unk46 = 0;
                data->unk190.unkB0 = 0;
                data->unk190.unkBE[0].unk4 = pitch;
                data->unk190.unkBE[0].unk0 &= ~1;
                data->unk190.unkBE[1].unk0 &= ~1;
            }
            break;
        case 1:
            d.vx = func_80022870(
                target->unk18.t[0] - pos.vx, target->unk18.t[2] - pos.vz);
            dx = target->unk18.t[0] - pos.vx;
            sc = D_8006FE08[data->unk2CC.unk34 & 0xFFF];
            if ((dx >> 12) * -(sc >> 16) +
                    ((target->unk18.t[2] - pos.vz) >> 12) * -(s16)sc <
                0) {
                d.vx = -d.vx;
            }
            top = pos.vy + 0x380000;
            d.vy = target->unk18.t[1] - top;
            pitch = func_800228AC(d.vx >> 12, d.vy >> 12);
            if (node >= 0) {
                pitch -= data->unk190.unkBE[0].unk2;
                qsc = D_8006FE08[pitch & 0xFFF];
                qs = qsc >> 16;
                c = (s16)qsc;
                mtx->m[0][0] = 0x1000;
                mtx->m[1][0] = 0;
                mtx->m[2][0] = 0;
                mtx->m[0][1] = 0;
                mtx->m[0][2] = 0;
                mtx->m[2][1] = qs;
                mtx->m[1][1] = c;
                mtx->m[1][2] = -qs;
                mtx->m[2][2] = c;
            } else {
                data->unk190.unkBE[0].unk4 = 0xC00 - pitch;
                data->unk190.unkBE[0].unk0 &= ~1;
            }
            break;
        }
    }
    return 1;
}
