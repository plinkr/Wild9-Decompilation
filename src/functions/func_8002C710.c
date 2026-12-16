// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "path.h"

// !FAKE: a do-while (0) statement macro in the original? Its loop notes give
// `hit` the weight that ranks it first in global-alloc (hit $a0, other $a1,
// dist $a2).
#define SET_TRUE(x)                                                            \
    do {                                                                       \
        (x) = 1;                                                               \
    } while (0)

static inline s32 func_8002C710_hit(
    EntityData* other, s32 pos, s32 limit, s32 bottom) {
    s32 hit = 0;

    if (other->props.velocity[1].speed <= 0) {
        return hit;
    }
    if ((pos >= limit && other->pathState.y >= pos && pos >= bottom) ||
        (other->props.unk4 & 0x80000)) {
        SET_TRUE(hit);
    }
    if (other->pathState.y - other->props.velocity[1].unk14 < pos &&
        other->pathState.y >= pos) {
        SET_TRUE(hit);
    }
    return hit;
}

void func_8002C710(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s32 pos = data->pathState.y;
    s16 angle = data->props.rot[2].angle + 0x400;
    s32 sc = D_8006FE08[angle & 0xFFF];
    s32 sin = sc >> 16;
    s32 cos = (s16)sc;
    EntityData* other = data->contact->data;
    s32 dist =
        PathStateMeasure(&data->pathState, &other->pathState, &data->target) >>
        12;
    s32 raised;
    s32 top;
    s32 bottom;
    s32 limit;
    s32 absDist;
    s32 width;
    CollisionBox* box;

    pos -= cos * dist;
    raised = pos + 0x1F4000;
    top = other->pathState.y - (other->props.height << 12);
    bottom = other->pathState.y - (other->props.height << 11);
    limit = bottom - other->props.velocity[1].unk14;
    absDist = dist;
    if (dist < 0) {
        absDist = -dist;
    }
    box = data->contactBox;
    width = (box->bounds.max[0] - box->bounds.min[0]) >> 13;
    width = width * sin >> 12;
    if (func_8002C710_hit(other, pos, limit, bottom)) {
        if (absDist < width) {
            data->props.rot[2].target = dist * 284 / width;
            other->props.slope = data->props.rot[2].angle;
            other->props.unk4 &= 0x80000;
            if (other->props.unk4 == 0) {
                if (dist < 0) {
                    data->props.rot[2].speed +=
                        -other->props.velocity[1].speed >> 18;
                } else {
                    data->props.rot[2].speed +=
                        other->props.velocity[1].speed >> 18;
                }
            }
            data->props.flags |= 0x1000000;
            other->pathState.y = pos;
            other->props.flags |= 0x2080000;
            other->props.velocity[1].speed =
                other->props.velocity[1].speed * other->props.unk30 >> 8;
        }
    } else if (top < raised && raised < bottom) {
        other->props.flags |= 0x1000000;
        other->pathState.y = raised + (other->props.height << 12);
        if (other->pathState.groundY < other->pathState.y) {
            other->pathState.y = other->pathState.groundY;
            data->props.rot[2].speed = -data->props.rot[2].speed;
        } else {
            other->props.unk4 &= 0x1000000;
            if (other->props.unk4 == 0) {
                if (dist < 0) {
                    data->props.rot[2].speed +=
                        -other->props.velocity[1].speed >> 15;
                } else {
                    data->props.rot[2].speed +=
                        other->props.velocity[1].speed >> 15;
                }
            }
        }
        other->props.velocity[1].speed >>= 1;
    }
}
