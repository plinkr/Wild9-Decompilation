// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8003E218(Entity* ent, s32* offset) {
    s32 vel[3];
    s32 pos[3];
    EntityData* data = ent->data;
    D_80077B14_Node* node;

    pos[0] = offset[0];
    pos[1] = offset[1] + (D_80077998 >> 14);
    pos[2] = offset[2];
    func_800227F8(pos, -(D_80077870 >> 1));
    func_80022780(pos, -D_80077898);
    pos[0] <<= 12;
    pos[1] <<= 12;
    pos[2] <<= 12;
    pos[0] += ent->unk18.t[0];
    pos[1] += ent->unk18.t[1];
    pos[2] += ent->unk18.t[2];
    vel[0] = (data->unk2CC.unk20 - D_8007D3D0[0]) * 2;
    vel[1] = (data->unk2CC.unk24 - D_8007D3D0[1]) * 2;
    vel[2] = (data->unk2CC.unk28 - D_8007D3D0[2]) * 2;
    node = func_80027B64(7, pos, vel, 0xE0);
    if (node != NULL) {
        node->sprite->unk4 = 0x64;
        node->unk44 = -0x32;
        // The ROM doubles the low byte (lbu), not the word (lw in the else).
        node->unkC.c.r = (u8)D_80077A44->unk54 * 2;
        node->unkC.c.g = (u8)D_80077A44->unk58 * 2;
        node->unkC.c.b = (u8)D_80077A44->unk5C * 2;
        node->unk3A = -D_80077898;
    }
    if (D_80077A44->unk4C == 1) {
        pos[1] = 0x1A8000 - ent->unk18.t[1];
        node = func_80027B64(7, pos, vel, 0xE0);
        if (node != NULL) {
            node->sprite->unk4 = 0x64;
            node->unk44 = -0x32;
            node->unkC.c.r = D_80077A44->unk54 >> 1;
            node->unkC.c.g = D_80077A44->unk58 >> 1;
            node->unkC.c.b = D_80077A44->unk5C >> 1;
            node->unk3A = -D_80077898;
        }
    }
}
