// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// Approximate distance from `ent` to the spawn point, or to `obj` without
// one: largest axis + 5/16 of the middle one + 1/4 of the smallest.
s32 func_8004BA0C(EntityData* ent, D_8007768C_Node* node, EntityData* obj) {
    s32 x;
    s32 y;
    s32 z;
    s32 tmp;

    if (node != NULL) {
        x = (ent->unk2CC.unk20 >> 12) - node->unk20;
        if (x < 0) {
            x = -x;
        }
        y = (ent->unk2CC.unk24 >> 12) - node->unk24;
        if (y < 0) {
            y = -y;
        }
        z = (ent->unk2CC.unk28 >> 12) - node->unk28;
        if (z < 0) {
            z = -z;
        }
    } else {
        x = (ent->unk2CC.unk20 >> 12) - (obj->unk2CC.unk20 >> 12);
        if (x < 0) {
            x = -x;
        }
        y = (ent->unk2CC.unk24 >> 12) - (obj->unk2CC.unk24 >> 12);
        if (y < 0) {
            y = -y;
        }
        z = (ent->unk2CC.unk28 >> 12) - (obj->unk2CC.unk28 >> 12);
        if (z < 0) {
            z = -z;
        }
    }
    if (z < y) {
        if (x < z) {
            tmp = z;
            z = y;
            y = tmp;
        } else if (y < x) {
            tmp = z;
            z = x;
            x = tmp;
        } else {
            tmp = z;
            z = y;
            y = x;
            x = tmp;
        }
    } else if (z < x) {
        tmp = z;
        z = x;
        x = y;
        y = tmp;
    } else if (y < x) {
        tmp = y;
        y = x;
        x = tmp;
    }
    return z + ((y * 5) >> 4) + (x >> 2);
}
