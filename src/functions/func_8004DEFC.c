// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_8004DEFC(Entity* ent, EntityData* data, func_80043764_Spot* spot) {
    s32 i;

    if (D_8007769C != NULL) {
        for (i = 0; i < 2; i++) {
            func_80050B18(D_8007769C->unk4, spot->unk4, &D_80073E0C);
        }
        func_80050B18(D_8007769C->unk4, spot->unk4, D_80073E18);
        D_8007769C = NULL;
    }
}
