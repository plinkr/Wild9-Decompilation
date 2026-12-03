// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8003D634(D_80077B14_Node* node) {
    s32 vel[3];
    s32 pos[3];
    s32 floor;
    s32 depth;
    s32 dx;
    s32 z;

    if (node->sprite->unk4 == 0) {
        return;
    }
    floor = D_80077A44->unkEC << 12;
    if (node->unk18 != floor) {
        node->unk20 = D_80077B88 << 9;
        node->unk28 = -D_80077824 << 8;
        node->unk14 += D_80077A44->unkE0 << 12;
        node->unk18 += D_80077A44->unkE4 << 12;
        node->unk1C += D_80077A44->unkE8 << 12;
        if (node->unk18 >= floor) {
            func_80027C48(node);
            if (D_80077A44 != &D_8006F9A4) {
                return;
            }
            vel[0] = 0;
            vel[1] = 0;
            vel[2] = 0;
            pos[0] = node->unk14;
            pos[1] = 0xC8000;
            pos[2] = node->unk1C;
            node = func_80027B64(9, pos, vel, 5);
            if (node == NULL) {
                return;
            }
            node->unk4C = func_8003D634;
            node->unkC.c.r = 0x54;
            node->unkC.c.g = 0x54;
            node->unkC.c.b = 0x94;
            node->unkC.c.step[0] = -4;
            node->unkC.c.step[1] = -4;
            node->unkC.c.step[2] = -10;
            node->unk38 = 0x400;
            node->unk3A = -D_80077808;
            node->sprite->unk4 = 0x19;
            return;
        }
    } else {
        if (D_80077A94 != 0) {
            node->unk20 = 0;
            node->unk28 = 0;
        } else {
            node->unk20 = D_80077B88 << 9;
            node->unk28 = -D_80077824 << 11;
        }
        node->sprite->unk4 += 5;
    }
    z = (node->unk1C >> 12) + 900;
    depth = z - D_80077C08[2];
    if (node->sprite == NULL) {
        return;
    }
    if (node->sprite->unk4 < 0x67 && depth >= 0) {
        dx = (node->unk14 >> 12) - D_80077C08[0];
        dx = dx >= 0 ? dx : -dx;
        if (depth >= dx) {
            return;
        }
    }
    func_80027C48(node);
}
