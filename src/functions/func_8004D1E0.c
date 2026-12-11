// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "rng.h"

void func_8004D1E0(Entity* ent, EntityData* data, func_80043764_Spot* spot) {
    D_8007B350_Type* state = &D_8007B350.vars;
    s32 index;
    s32 base;
    s32 sound;
    D_80077B14_Node* node;

    index = RngNext() & 3;
    if (index == D_80077698) {
        index = (index + 1) & 3;
    }
    D_80077698 = index;
    // A separate `base`: the ROM adds 3 to the index before the level offset.
    base = index + 3;
    sound = base + state->unk3F0 * 4;
    func_8004F5F4(sound, 0x3FFF, func_80034920(&data->unkF8), 1);
    node = func_80027AD8(0);
    if (node != NULL) {
        func_800278E0(node->sprite, 0x35);
        node->unkC.c.r = 0x40;
        node->unkC.c.g = 0x40;
        node->unkC.c.b = 0x40;
        node->unk14 = spot->unk4[0];
        node->unk18 = spot->unk4[1];
        node->unk1C = spot->unk4[2];
        node->unk28 = state->unk3B8;
        if (data->props.unk45 == -1) {
            node->sprite->unkC |= 1;
        }
    }
    D_8007B350.vars.unk130 = 2;
}
