// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "camera.h"
#include "script.h"
#include "world.h"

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

    target = ScriptSelectEntity(ent, which);
    if (target != NULL) {
        if (node >= 0) {
            child = ent->parts;
            i = node;
            while (i--) {
                if (child == NULL) {
                    break;
                }
                child = child->next;
            }
            if (child == NULL) {
                g_ErrorCount++;
                return 1;
            }
            mtx = &child->matrix;
            data->lockedParts |= 1 << node;
            pos.vx = ent->matrix.t[0] + (mtx->t[0] << 12);
            pos.vy = ent->matrix.t[1] + (mtx->t[1] << 12);
            pos.vz = ent->matrix.t[2] + (mtx->t[2] << 12);
        } else {
            pos.vx = ent->matrix.t[0];
            pos.vy = ent->matrix.t[1];
            pos.vz = ent->matrix.t[2];
            mtx = &ent->matrix;
        }
        switch (mode) {
        case 0:
            d.vx = target->matrix.t[0] - pos.vx;
            d.vy = target->matrix.t[1] - pos.vy;
            d.vz = target->matrix.t[2] - pos.vz;
            dist = ApproxDist2d(d.vx, d.vz);
            pitch = Atan2(d.vy >> 12, dist >> 12);
            yaw = Atan2(d.vx >> 12, d.vz >> 12);
            if (node >= 0) {
                pitch -= data->props.rot[0].angle;
                back = yaw + 0x800;
                yaw = back - data->props.rot[1].angle;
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
                data->props.rot[1].target = yaw - 0x400;
                data->props.flags &= ~0x600;
                data->props.unk46 = 0;
                data->props.unkB0 = 0;
                data->props.rot[0].target = pitch;
                data->props.rot[0].flags &= ~1;
                data->props.rot[1].flags &= ~1;
            }
            break;
        case 1:
            d.vx = ApproxDist2d(
                target->matrix.t[0] - pos.vx, target->matrix.t[2] - pos.vz);
            dx = target->matrix.t[0] - pos.vx;
            sc = D_8006FE08[data->pathState.angle & 0xFFF];
            if ((dx >> 12) * -(sc >> 16) +
                    ((target->matrix.t[2] - pos.vz) >> 12) * -(s16)sc <
                0) {
                d.vx = -d.vx;
            }
            top = pos.vy + 0x380000;
            d.vy = target->matrix.t[1] - top;
            pitch = Atan2(d.vx >> 12, d.vy >> 12);
            if (node >= 0) {
                pitch -= data->props.rot[0].angle;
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
                data->props.rot[0].target = 0xC00 - pitch;
                data->props.rot[0].flags &= ~1;
            }
            break;
        }
    }
    return 1;
}
