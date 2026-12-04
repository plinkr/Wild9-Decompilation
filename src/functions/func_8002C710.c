// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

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

    if (other->unk190.unk4C[1].unk0 <= 0) {
        return hit;
    }
    if ((pos >= limit && other->unk2CC.unk24 >= pos && pos >= bottom) ||
        (other->unk190.unk4 & 0x80000)) {
        SET_TRUE(hit);
    }
    if (other->unk2CC.unk24 - other->unk190.unk4C[1].unk14 < pos &&
        other->unk2CC.unk24 >= pos) {
        SET_TRUE(hit);
    }
    return hit;
}

void func_8002C710(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s32 pos = data->unk2CC.unk24;
    s16 angle = data->unk190.unkBE[2].unk2 + 0x400;
    s32 sc = D_8006FE08[angle & 0xFFF];
    s32 sin = sc >> 16;
    s32 cos = (s16)sc;
    EntityData* other = data->unk3D8->data;
    s32 dist =
        func_80018B7C(&data->unk2CC, &other->unk2CC, &data->unk3B4) >> 12;
    s32 raised;
    s32 top;
    s32 bottom;
    s32 limit;
    s32 absDist;
    s32 width;
    func_80027E24_Box* box;

    pos -= cos * dist;
    raised = pos + 0x1F4000;
    top = other->unk2CC.unk24 - (other->unk190.unk36 << 12);
    bottom = other->unk2CC.unk24 - (other->unk190.unk36 << 11);
    limit = bottom - other->unk190.unk4C[1].unk14;
    absDist = dist;
    if (dist < 0) {
        absDist = -dist;
    }
    box = data->unk3DC;
    width = (box->unk8.max[0] - box->unk8.min[0]) >> 13;
    width = width * sin >> 12;
    if (func_8002C710_hit(other, pos, limit, bottom)) {
        if (absDist < width) {
            data->unk190.unkBE[2].unk4 = dist * 284 / width;
            other->unk190.unk10E = data->unk190.unkBE[2].unk2;
            other->unk190.unk4 &= 0x80000;
            if (other->unk190.unk4 == 0) {
                if (dist < 0) {
                    data->unk190.unkBE[2].unk6 +=
                        -other->unk190.unk4C[1].unk0 >> 18;
                } else {
                    data->unk190.unkBE[2].unk6 +=
                        other->unk190.unk4C[1].unk0 >> 18;
                }
            }
            data->unk190.unk0 |= 0x1000000;
            other->unk2CC.unk24 = pos;
            other->unk190.unk0 |= 0x2080000;
            other->unk190.unk4C[1].unk0 =
                other->unk190.unk4C[1].unk0 * other->unk190.unk30 >> 8;
        }
    } else if (top < raised && raised < bottom) {
        other->unk190.unk0 |= 0x1000000;
        other->unk2CC.unk24 = raised + (other->unk190.unk36 << 12);
        if (other->unk2CC.unk18 < other->unk2CC.unk24) {
            other->unk2CC.unk24 = other->unk2CC.unk18;
            data->unk190.unkBE[2].unk6 = -data->unk190.unkBE[2].unk6;
        } else {
            other->unk190.unk4 &= 0x1000000;
            if (other->unk190.unk4 == 0) {
                if (dist < 0) {
                    data->unk190.unkBE[2].unk6 +=
                        -other->unk190.unk4C[1].unk0 >> 15;
                } else {
                    data->unk190.unkBE[2].unk6 +=
                        other->unk190.unk4C[1].unk0 >> 15;
                }
            }
        }
        other->unk190.unk4C[1].unk0 >>= 1;
    }
}
