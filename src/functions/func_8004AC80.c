// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

void func_8004AC80(ScriptCtx* ctx) {
    EntityData* data;
    EntityData* other;
    CollisionBox* box;
    s32 dir;

    data = ctx->unk44->data;
    other = data->contact->data;
    if (D_8007F630.unk64 != 0 || D_8007F630.unk68 != 0) {
        return;
    }
    box = data->contactBox;
    if (box->type != BOX_ATTACK || other->contactBox->type != BOX_HURT) {
        return;
    }
    if (box->unk5 != 4) {
        D_8007F630.unk3C |= 1 << (box->unk5 - 1);
        D_8007F630.unk20 = other;
        return;
    }
    D_80077944 = 1;
    dir = 0;
    if (other->contactBox->bounds.min[0] > 0) {
        if (other->contactBox->bounds.min[0] <
            data->contactBox->bounds.min[0]) {
            dir |= 2;
        } else {
            dir |= 1;
        }
    } else if (
        data->contactBox->bounds.min[0] < other->contactBox->bounds.min[0]) {
        dir |= 1;
    } else {
        dir |= 2;
    }
    if (other->contactBox->bounds.min[1] > 0) {
        if (other->contactBox->bounds.min[1] <
            data->contactBox->bounds.min[1]) {
            dir |= 8;
        } else {
            dir |= 4;
        }
    } else if (
        data->contactBox->bounds.min[1] < other->contactBox->bounds.min[1]) {
        dir |= 4;
    } else {
        dir |= 8;
    }
    if (dir & 2) {
        if (D_8007F630.unk10 < 0x40) {
            D_8007F630.unk10 += 0x18;
        }
    } else if (dir & 1) {
        if (D_8007F630.unk10 > -0x40) {
            D_8007F630.unk10 -= 0x18;
        }
    }
    if (dir & 8) {
        if (D_8007F630.unk14 < 0x40) {
            D_8007F630.unk14 += 0x18;
        }
    } else if (dir & 4) {
        if (D_8007F630.unk14 > -0x40) {
            D_8007F630.unk14 -= 0x18;
        }
    }
}
