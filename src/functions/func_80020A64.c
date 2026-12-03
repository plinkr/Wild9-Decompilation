// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// Keeps the first ATX2 chunk of an object type and counts them, like
// func_80020A38 does for the level.
void func_80020A64(func_8003ABF4_Node* data, D_8007CDD8_Ent* ent) {
    if (ent->unk9C == NULL) {
        ent->unk9C = data;
    }
    ent->unkA0++;
}
