// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "script_native.h"

void func_80053B28(void) {
    D_8007B2F0_Type* hud;
    s32 value;

    hud = &D_8007B2F0;
    if (D_800777E0 == NULL) {
        return;
    }
    if (D_8007B350.vars.weapon != 4) {
        func_800538C8(
            hud->unk48,
            D_8007B350.words[g_Weapons[D_800777E0->unk160[0]].ammoVar], 5);
    } else {
        value = D_8007B350.words[g_Weapons[D_800777E0->unk160[0]].ammoVar];
        if ((hud->unk48[0] >> 8) < value) {
            func_800538C8(hud->unk48, value, 6);
        } else {
            func_800538C8(hud->unk48, value, 8);
        }
    }
    hud->unk58 = g_Weapons[D_800777E0->unk160[0]].unk4 << 8;
    if (hud->unk54 < hud->unk58) {
        hud->unk54 += 0x100;
    }
    if (hud->unk54 > hud->unk58) {
        hud->unk54 -= 0x100;
    }
}
