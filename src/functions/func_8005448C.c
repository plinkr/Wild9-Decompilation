// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8005448C(Entity* ent, EntityData* data) {
    func_800538C8(D_8007D2B0, D_8007B350.vars.unk8, 5);
    data->pauseDraw = func_80054138;
    func_80054138(ent);
    if (D_8007C788[0].unk4 & 0x400000) {
        D_80077A50 = 1;
    }
    if (D_8007C788[0].unk4 & 0x20000000) {
        D_80077A50 = 2;
    }
    if (D_800778A4 != 0) {
        D_800778A4--;
    }
}
