// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "script_native.h"

void func_8003E5C0(void) {
    EntityData* data = D_80077BF8->data;
    TexAnim* first;

    data->props.rot[1].angle = 0x800;
    data->props.hitPoints = 999;
    data->props.unk45 = 0;
    data->props.unkB8 = 0;
    data->props.unkBA = 0;
    data->props.unkBC = 0;
    data->animTime = 0;
    data->flags.half[0] |= 0x100;
    data->props.flags &= ~0x80;
    data->animFlags &= 0x7F;
    first = data->texAnims;
    D_80077924 = 0;
    if (first != NULL && data->texAnimCount != 0) {
        first->flags |= 1;
        first->frameStep = 0;
        if (D_80077BAC >= 2) {
            first->frame = 0x200;
        } else {
            first->frame = 0x100;
        }
    }
    D_80077910 = -1;
    D_800779EC = 1;
    D_80077808 = 0;
    D_800777F0 = 0;
    D_80077BDC = 0;
    D_80077888 = 0;
    D_80077A28 = 0;
    D_80077828 = 0;
    D_80077BEC = 0;
    D_800777C4 = 0;
    D_80077B88 = 0;
    D_80077A94 = 0;
    D_80077BE8 = 0;
    D_80077964 = 0;
    D_80077A38 = 0;
    D_80077B90 = 0;
    D_80077984 = 0;
    D_8007796C = 0;
    D_800777E8 = 0;
    D_80077B74 = 0;
    D_80077BA8 = 0;
    D_80077824 = D_80077A44->unk28;
    D_80077C08[1] = 0xE0;
    D_80077C08[2] = -0x1500;
    D_8007BCB0[0] = 0;
    D_80077C08[0] = 0;
    D_8007BCB0[1] = -0xE4000;
    D_8007BCB0[2] = -0x1805000;
    D_8007BF40[0] = 0;
    D_8007BF40[1] = 0;
    D_8007BF40[2] = 0;
    D_800777FC = 0;
    D_800779C0 = 0;
    D_80077858 = 0;
    D_80077AD8 = 0;
    D_80077BCC = 0;
    if (D_8007B350.vars.difficulty == DIFFICULTY_EASY) {
        D_800778B8 = D_80077A44->unk30;
    } else {
        D_800778B8 = D_80077A44->unk2C;
    }
    D_80077BF0 = 0;
    D_800779BC = 0;
    D_80077774 = 0;
    D_80077BB8 = 0;
    D_800778D8 = -1;
    D_800779FC = 0;
    D_800779F4 = 0;
    D_80077A00 = 0;
    D_800779F8 = 0;
    func_8003CA88();
    func_8003CEEC();
    if (D_80077A44->unk40 == 0) {
        func_8003C9FC();
    } else {
        D_8007B350.vars.unk30C = 0;
        D_8007B350.vars.unk310 = 0;
    }
    WeaponSelect(data, -1);
    if (D_80077A44->unk20 == 1) {
        func_8003C398();
    }
    if (D_80077A44->unk10 == 1) {
        func_8003C784();
    }
    if (D_80077A44->unk3C == 1) {
        data = D_80077758->data;
        data->props.flags &= ~0xC0;
    }
    func_8003C13C(D_80077BF8);
    if (D_80077A44->unk40 == 0) {
        func_8003C174(D_80077BF8, -1, 0x13);
        func_8003C174(D_80077BF8, -1, 0x14);
        func_8003C174(D_80077BF8, -1, 0x15);
        func_8003C174(D_80077BF8, -1, 0x16);
        if (D_80077A44->unk3C == 1) {
            func_8003C104(D_80077758);
            func_8003C174(D_80077758, 0x13, -1);
            func_8003C174(D_80077758, 0x14, -1);
            func_8003C174(D_80077758, 0x15, -1);
        }
    }
    D_8007B350.vars.bgLayers[0].originY = D_80077A44->unkC;
    D_8007B350.vars.bgLayers[1].originY = D_80077A44->unkC;
    D_80077C00 = NULL;
}
