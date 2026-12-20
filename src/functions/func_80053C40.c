// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "script_native.h"

void func_80053C40(void) {
    D_8007B2F0_Type* hud;

    hud = &D_8007B2F0;
    if (D_800777E0 == NULL) {
        return;
    }
    if (D_8007B350.vars.unk4E8 != 0) {
        func_800522A4(D_8007B350.vars.unk4E8 * 8);
        func_80052258(D_8007B350.vars.unk4E8 * 8);
        if (D_8007B350.vars.difficulty == DIFFICULTY_EASY) {
            func_800522A4(D_8007B350.vars.unk4E8 * 8);
            func_80052258(D_8007B350.vars.unk4E8 * 8);
        }
        D_8007B350.vars.unk4E8 = 0;
    }
    if (D_800777E0->props.hitPoints >= 1000) {
        D_800777E0->props.hitPoints = 999;
    }
    if (hud->unk0 < D_800777E0->props.hitPoints) {
        hud->unk0 += 20;
        if (D_800777E0->props.hitPoints < hud->unk0) {
            hud->unk0 = D_800777E0->props.hitPoints;
        }
    } else if (D_800777E0->props.hitPoints < hud->unk0) {
        hud->unk0 -= 20;
        if (hud->unk0 < D_800777E0->props.hitPoints) {
            hud->unk0 = D_800777E0->props.hitPoints;
        }
    }
    if (hud->unk4 < D_8007B350.vars.unk2E0) {
        hud->unk4 += 20;
        if (D_8007B350.vars.unk2E0 < hud->unk4) {
            hud->unk4 = D_8007B350.vars.unk2E0;
        }
    } else if (D_8007B350.vars.unk2E0 < hud->unk4) {
        hud->unk4 -= 20;
        if (hud->unk4 < D_8007B350.vars.unk2E0) {
            hud->unk4 = D_8007B350.vars.unk2E0;
        }
    }
    if (D_8007B350.words[g_Weapons[D_800777E0->unk160[0]].ammoVar] == 0) {
        WeaponSelect(D_800777E0, -1);
    }
    func_800538C8(hud->unk3C, D_8007B350.vars.unk100, 5);
    func_800538C8(hud->unk30, D_8007B350.vars.unkC - 1, 5);
    func_800539C0(&hud->unk1C, D_800777E0->props.hitPoints);
    func_800539C0(&hud->unk8, D_8007B350.vars.unk2E0);
    if (hud->unk0 <= 0) {
        func_80052258(-10);
    } else if (D_800777E0 == NULL || D_800777E0->unk160[1] >= 0) {
        func_80052258(10);
    }
}
