// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "rng.h"

void func_800458A8(ScriptCtx* ctx) {
    s32 offset[3];
    Entity* ent;
    EntityData* data;
    D_8007BD18_Slot* slot;
    EntityData* other;
    s32 sound;

    ent = ctx->unk44;
    data = ent->data;
    slot = &D_8007BD18[data->unk160[0]];
    other = data->contact->data;
    if (data->contactBox->type != BOX_ATTACK ||
        other->contactBox->type != BOX_HURT) {
        return;
    }
    if (other->classId == 0x10) {
        if (D_800779B8 > 0) {
            D_800779B8--;
            D_80077788 = 0x46;
            if (D_80077A44 == &D_8006F8B4) {
                sound = (RngNext() & 1) ? 0x6A : 0x6B;
            } else if (D_80077A44 == &D_8006F9A4) {
                sound = (RngNext() & 1) ? 0x62 : 0x63;
            } else {
                sound = (RngNext() & 1) ? 0x4B : 0x4C;
            }
            func_8004F5F4(sound, 0x3FFF, 0x40, 1);
        }
        D_80077B70 = 10;
    } else {
        if (slot->unk1C == 1) {
            return;
        }
        if (D_80077A0C[other->unk160[0]] == 2 ||
            D_80077A0C[other->unk160[0]] == 3) {
            return;
        }
        D_80077A08 = 1;
    }
    offset[0] = 0;
    offset[1] = 0xA0000;
    offset[2] = -0x320000;
    func_8003DB94(ent, offset);
    D_80077828 = 10;
    data->flags.half[0] |= ENTITY_REMOVE;
    slot->unk14 = 0;
}
