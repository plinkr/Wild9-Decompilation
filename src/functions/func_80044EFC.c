// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "rng.h"

void func_80044EFC(ScriptCtx* ctx) {
    s32 delta[3];
    Entity* ent;
    EntityData* data;
    EntityData* other;
    s32 index;
    s32 state;
    s32 dx;
    s32 dz;
    s32 sound;

    ent = ctx->unk44;
    data = ent->data;
    other = data->contact->data;
    index = data->unk160[0];
    if (data->contactBox->type != BOX_ATTACK ||
        other->contactBox->type != BOX_HURT) {
        return;
    }
    state = D_80077A0C[other->unk160[0]];
    if (state == 2) {
        return;
    }
    if (state == 3) {
        return;
    }
    dx = other->pathState.x - data->pathState.x;
    delta[0] = ABS(dx);
    dz = other->pathState.z - data->pathState.z;
    delta[2] = ABS(dz);
    if (D_80077A44 == &D_8006F8B4 && D_800779B8 <= 0) {
        if (delta[2] <= 0x63FFF) {
            D_80077A18 = 100;
        }
        return;
    }
    if (D_80077A44->unk40 == 0) {
        if (delta[2] <= 0x63FFF && delta[0] <= 0x63FFF) {
            if (other->pathState.x > data->pathState.x) {
                D_80077870 += 0x200;
            } else {
                D_80077870 -= 0x200;
            }
            D_80077B70 = 0xFA;
            delta[0] = 0;
            delta[1] = 0;
            delta[2] = 0;
            func_8003DB94(ent, delta);
            if (D_80077A44 == &D_8006F8B4) {
                sound = (RngNext() & 1) ? 0x6A : 0x6B;
            } else if (D_80077A44 == &D_8006F9A4) {
                switch (RngNext() & 3) {
                default:
                case 0:
                    sound = 0x62;
                    break;
                case 1:
                    sound = 0x63;
                    break;
                case 2:
                    sound = 0x66;
                    break;
                }
            } else {
                sound = (RngNext() & 1) ? 0x4B : 0x4C;
            }
            func_8004F5F4(sound, 0x3FFF, 0x40, 1);
        }
        D_80077994 = 1;
        D_80077B50 = -200;
        D_80077B98 = data->pathState.x > other->pathState.x;
        return;
    }
    if (delta[0] <= 0x18FFFF && D_80077A0C[other->unk160[0]] < 2) {
        if (D_800779B8 > 0) {
            D_80077A0C[other->unk160[0]] = 0x400;
            func_8004F5F4(0x6F, D_800779CC, 0x40, 1);
        } else {
            D_80077A0C[index] = 0x800;
        }
    }
}
