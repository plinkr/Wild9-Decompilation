// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_80027790(void) {
    D_80077B14_Node* var_s0;

    for (var_s0 = D_800779A0; var_s0 != NULL; var_s0 = var_s0->next) {
        if ((var_s0->unkB == 0) && (func_80027810(var_s0->sprite) != 0) &&
            !(var_s0->unkA & 4)) {
            var_s0->unkC.c.unk6 = 1;
        }
    }
}
