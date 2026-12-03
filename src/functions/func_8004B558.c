// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8004B558(D_8007768C_List* list) {
    func_80019718_State state;
    D_8007768C_Node** link;
    D_8007768C_Node* node;
    D_8007768C_Node* saved;
    func_80028B98_Rec* rec;
    Entity* ent;
    EntityData* data;
    s32 count;
    s32 i;

    if (list == NULL) {
        return;
    }
    func_80018990(&state, D_80077B1C);
    count = 0;
    link = &list->unk10;
    for (i = list->unk0, node = list->unk4; i != 0; i--, node++) {
        node->unk16 <<= 4;
        if ((node->unk10 & 1) && node->unk20 == 0 && node->unk28 == 0) {
            state.unk4 = state.unk0 + node->unk12;
            state.unkE = node->unk14;
            state.unk10 = node->unk16;
            func_800185C4(&state);
            node->unk20 = state.unk14 >> 12;
            // Operand order picks the addu registers.
            node->unk24 = (state.unk18 >> 12) + node->unk24;
            node->unk28 = state.unk1C >> 12;
        }
        if (node->unk10 & 2) {
            continue;
        }
        rec = func_80028B28(node->unkC, node->unkE);
        if (rec == NULL) {
            continue;
        }
        node->unk18 = rec->unk2;
        node->unk1A = rec->unk4;
        node->unk1C = rec->unk6;
        node->unk1E = rec->unk8;
        switch (node->unkC) {
        case 0x25:
            if (node->unkE == 0) {
                D_8007B350.vars.unkFC += 1;
            }
            break;
        case 0xA5:
            D_8007B350.vars.unkFC += 5;
            break;
        case 0xA6:
            D_8007B350.vars.unkFC += 10;
            break;
        case 0x32:
            if (!(node->unk4 & 0x100)) {
                D_8007B350.vars.unk3FC += 1;
            }
            break;
        case 0x2B:
        case 0xB4:
        case 0xEA:
            if (node->unkE == 0) {
                D_8007B350.vars.unk3FC += 1;
            }
            break;
        case 0x2A:
        case 0x52:
        case 0x71:
        case 0x75:
        case 0x77:
        case 0xA4:
        case 0xC0:
        case 0xC5:
            D_8007B350.vars.unk3FC += 1;
            break;
        case 0xD:
            D_8007B350.vars.unk3FC += 3;
            break;
        }
        if (node->unkC == 2) {
            node->next = NULL;
            if (D_80077938 == NULL) {
                node->unk8 = func_80028B98(node->unkC, 0);
                if (node->unk8 != NULL) {
                    ent = node->unk8;
                    data = ent->data;
                    D_80077938 = ent;
                    data->unk190.unk0 |= 0xCE2;
                    D_800777E0 = data;
                    func_800188E8(
                        &data->unk2CC, node->unk12, node->unk14, node->unk16);
                    data->unk2CC.unk24 = ent->unk18.t[1] = node->unk24 << 12;
                    if (((data->unk2CC.unk20 - data->unk2CC.unk14) |
                         (data->unk2CC.unk24 - data->unk2CC.unk18) |
                         (data->unk2CC.unk28 - data->unk2CC.unk1C)) == 0) {
                        data->unk190.unk0 |= 0x40000;
                    }
                }
            }
        } else if (node->unkC == 0x95) {
            node->next = NULL;
            node->unk8 = func_80028B98(node->unkC, 0);
            if (node->unk8 != NULL) {
                ent = node->unk8;
                ent->unkC.half[0] |= 4;
            }
        } else {
            *link = node;
            link = &node->next;
            count++;
        }
    }
    *link = NULL;
    if (count == 0) {
        count = 1;
    }
    saved = func_8001E7BC(count * sizeof(D_8007768C_Node));
    D_80077690 = saved;
    for (node = D_8007768C->unk10; node != NULL; node = node->next) {
        func_8004B260(saved, node);
        saved++;
    }
}
