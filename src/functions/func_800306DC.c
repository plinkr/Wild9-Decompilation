// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "world.h"
#include "rng.h"
#include "particle.h"

// Sets `dst` (op `=` or `+=`) from params[i], randomised when bit i of
// `random` is set.
#define PARAM(dst, op, desc, random, i)                                        \
    if ((random) & (1 << (i))) {                                               \
        dst op(desc)->u.params[i].base +                                       \
            RngBelow((desc)->u.params[i].range + 1) *                          \
                (desc)->u.params[i].step;                                      \
    } else {                                                                   \
        dst op(desc)->u.params[i].base;                                        \
    }

void func_800306DC(
    func_800306DC_Desc* desc, Entity* ent, s32* origin, s32 angle) {
    s32 pos[3];
    s32 vel[3];
    s32 tmp[3];
    s32 tmp2[3];
    MATRIX mat;
    MATRIX out;
    s32 random;
    s32 enable;
    s32 count;
    Entity* child;
    EntityData* data;
    EntityPoint* spot;
    u8 n;
    s32 i;
    s32 kind;

    random = desc->unk190;
    enable = desc->unk18C;
    PARAM(count, =, desc, random, 31)
    while (count != 0) {
        pos[0] = 0;
        pos[1] = 0;
        pos[2] = 0;
        if (enable & (1 << 25)) {
            s32 radius;
            s32 angle1;
            s32 angle2;
            s32 value;
            s32 value2;
            s16 cos;
            s32 sin;

            PARAM(radius, =, desc, random, 25)
            PARAM(angle1, =, desc, random, 26)
            PARAM(angle2, =, desc, random, 27)
            value = D_8006FE08[angle1 & 0xFFF];
            cos = value;
            sin = value >> 16;
            vel[1] = radius * cos;
            vel[2] = (radius * sin) >> 12;
            value2 = D_8006FE08[angle2 & 0xFFF];
            cos = value2;
            sin = value2 >> 16;
            vel[0] = vel[2] * cos;
            vel[2] = vel[2] * sin;
        } else {
            vel[0] = 0;
            vel[1] = 0;
            vel[2] = 0;
        }
        if (enable & (1 << 30)) {
            s32 radius;
            s32 dist;
            s32 angle1;
            s32 angle2;
            s32 value;
            s32 value2;
            s32 cos;
            s32 sin;

            PARAM(radius, =, desc, random, 30)
            PARAM(angle1, =, desc, random, 28)
            PARAM(angle2, =, desc, random, 29)
            value = D_8006FE08[angle1 & 0xFFF];
            sin = value >> 16;
            cos = (s16)value;
            tmp[0] = vel[0] >> 12;
            tmp[1] = vel[1] >> 12;
            tmp[2] = vel[2] >> 12;
            pos[1] += radius * cos;
            vel[1] = tmp[1] * cos - tmp[0] * sin;
            vel[0] = tmp[0] * cos + tmp[1] * sin;
            tmp[0] = vel[0] >> 12;
            // Two statements: set once, dist is scheduled later and the
            // block's registers shift by one.
            dist = radius * sin;
            dist >>= 12;
            value2 = D_8006FE08[angle2 & 0xFFF];
            sin = value2 >> 16;
            cos = (s16)value2;
            pos[0] += dist * cos;
            pos[2] += dist * sin;
            vel[0] = tmp[0] * cos - tmp[2] * sin;
            vel[2] = tmp[2] * cos + tmp[0] * sin;
        }
        if (enable & (1 << 6)) {
            PARAM(pos[0], +=, desc, random, 6)
        }
        if (enable & (1 << 7)) {
            PARAM(pos[1], +=, desc, random, 7)
        }
        if (enable & (1 << 8)) {
            PARAM(pos[2], +=, desc, random, 8)
        }
        if (enable & (1 << 9)) {
            PARAM(vel[0], +=, desc, random, 9)
        }
        if (enable & (1 << 10)) {
            PARAM(vel[1], +=, desc, random, 10)
        }
        if (enable & (1 << 11)) {
            PARAM(vel[2], +=, desc, random, 11)
        }
        if (!(desc->unk189 & 4)) {
            s32 value;
            s16 cos;
            s16 sin;

            value = D_8006FE08[angle & 0xFFF];
            cos = value;
            sin = value >> 16;
            tmp2[0] = pos[0] >> 12;
            tmp2[1] = pos[1] >> 12;
            tmp2[2] = pos[2] >> 12;
            tmp[0] = vel[0] >> 12;
            tmp[1] = vel[1] >> 12;
            tmp[2] = vel[2] >> 12;
            vel[0] = tmp[0] * cos + tmp[2] * sin;
            vel[2] = tmp[2] * cos - tmp[0] * sin;
            pos[0] = tmp2[0] * cos + tmp2[2] * sin;
            pos[2] = tmp2[2] * cos - tmp2[0] * sin;
        }
        if (desc->unk186 >= 0 && ent != NULL) {
            child = ent->parts;
            n = desc->unk186;
            while (--n != 0xFF) {
                if (child == NULL) {
                    break;
                }
                child = child->next;
            }
            if (child != NULL) {
                mat.m[0][0] = child->matrix.m[0][0];
                mat.m[1][0] = child->matrix.m[1][0];
                mat.m[2][0] = child->matrix.m[2][0];
                mat.m[0][1] = child->matrix.m[0][1];
                mat.m[1][1] = child->matrix.m[1][1];
                mat.m[2][1] = child->matrix.m[2][1];
                mat.m[0][2] = child->matrix.m[0][2];
                mat.m[1][2] = child->matrix.m[1][2];
                mat.m[2][2] = child->matrix.m[2][2];
                mat.t[0] = child->matrix.t[0] << 12;
                mat.t[1] = child->matrix.t[1] << 12;
                mat.t[2] = child->matrix.t[2] << 12;
                MatrixCompose(&ent->matrix, &mat, &out);
                pos[0] += out.t[0];
                pos[1] += out.t[1];
                pos[2] += out.t[2];
            } else {
                pos[0] += ent->matrix.t[0];
                pos[1] += ent->matrix.t[1];
                pos[2] += ent->matrix.t[2];
            }
        } else if (desc->unk187 >= 0 && ent != NULL) {
            data = ent->data;
            spot = data->points;
            kind = desc->unk187;
            for (i = 0; i < data->boxCounts[5]; i++, spot++) {
                if (spot->id == kind) {
                    pos[0] += spot->pos[0];
                    pos[1] += spot->pos[1];
                    pos[2] += spot->pos[2];
                    break;
                }
            }
            data = ent->data;
            if (i == data->boxCounts[5]) {
                pos[0] += origin[0];
                pos[1] += origin[1];
                pos[2] += origin[2];
            }
        } else if (!(desc->unk189 & 4)) {
            pos[0] += origin[0];
            pos[1] += origin[1];
            pos[2] += origin[2];
        }
        D_80077710 = ParticleSpawn(desc->unk184, pos, vel, desc->unk180);
        if (D_80077710 == NULL) {
            return;
        }
        if (enable & (1 << 12)) {
            PARAM(D_80077710->accelX, =, desc, random, 12)
        }
        if (enable & (1 << 13)) {
            PARAM(D_80077710->accelY, =, desc, random, 13)
        }
        if (enable & (1 << 14)) {
            PARAM(D_80077710->accelZ, =, desc, random, 14)
        }
        if (enable & (1 << 0)) {
            PARAM(D_80077710->color.c.r, =, desc, random, 0)
        }
        if (enable & (1 << 1)) {
            PARAM(D_80077710->color.c.g, =, desc, random, 1)
        }
        if (enable & (1 << 2)) {
            PARAM(D_80077710->color.c.b, =, desc, random, 2)
        }
        if (enable & (1 << 3)) {
            PARAM(D_80077710->color.c.step[0], =, desc, random, 3)
        }
        if (enable & (1 << 4)) {
            PARAM(D_80077710->color.c.step[1], =, desc, random, 4)
        }
        if (enable & (1 << 5)) {
            PARAM(D_80077710->color.c.step[2], =, desc, random, 5)
        }
        if (enable & (1 << 15)) {
            PARAM(D_80077710->scaleStep, =, desc, random, 15)
        }
        if (enable & (1 << 16)) {
            PARAM(D_80077710->color.c.life, =, desc, random, 16)
        }
        if (enable & (1 << 17)) {
            PARAM(D_80077710->rotX, =, desc, random, 17)
        }
        if (enable & (1 << 18)) {
            PARAM(D_80077710->rotY, =, desc, random, 18)
        }
        if (enable & (1 << 19)) {
            PARAM(D_80077710->rotZ, =, desc, random, 19)
        }
        if (enable & (1 << 20)) {
            PARAM(D_80077710->spinX, =, desc, random, 20)
        }
        if (enable & (1 << 21)) {
            PARAM(D_80077710->spinY, =, desc, random, 21)
        }
        if (enable & (1 << 22)) {
            PARAM(D_80077710->spinZ, =, desc, random, 22)
        }
        if (enable & (1 << 23)) {
            PARAM(D_80077710->sprite->scale, =, desc, random, 23)
        }
        if (enable & (1 << 24)) {
            PARAM(D_80077710->sprite->frameStep, =, desc, random, 24)
        }
        D_80077710->update = D_8006E72C[desc->unk188];
        D_80077710->sprite->flags |= desc->unk189;
        switch (desc->unk180 & 0xFF00) {
        case 0x100:
            D_80077710->arg.ptr = ent;
            break;
        case 0x200: {
            EntityData* owner = ent->data;

            D_80077710->arg.val =
                owner->props.rot[1].angle + owner->pathState.angle + 0x400;
            break;
        }
        case 0x300:
            D_80077710->arg.ptr = (u8*)desc + desc->unk194;
            break;
        default:
            D_80077710->arg.val = desc->unk194;
            break;
        }
        count--;
    }
}
