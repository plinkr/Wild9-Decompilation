// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "frame.h"

void func_80014CF0(void) {
    D_800779AC_Data* data;
    D_8007B350_Slot* slot;
    s32 flags;
    s32 i;

    flags = D_8007B350.vars.unk334[0].unk4 | D_8007B350.vars.unk334[1].unk4 |
            D_8007B350.vars.unk334[2].unk4;
    if (flags == 0) {
        SET_BG_COLOR();
    } else {
        g_CurDrawEnv->draw.isbg = 0;
    }
    flags = D_8007B350.vars.unk334[0].unk8 | D_8007B350.vars.unk334[1].unk8 |
            D_8007B350.vars.unk334[2].unk8;
    data = D_800779AC->data;
    for (i = 0, slot = D_8007B350.vars.unk334; i < 3; i++, slot++) {
        if (D_8007B350.vars.unk308 == 0) {
            slot->unk14 = slot->unk1C;
            slot->unk18 = slot->unk20;
            if (slot->unk8 & 8) {
                slot->unk14 += -(data->unk6 >> 3) + (g_LogicFrameCount >> 1);
            } else if (!(slot->unk8 & 4)) {
                slot->unk14 -= data->unk6 >> 3;
            }
            if (slot->unk8 & 0x10) {
                slot->unk18 +=
                    ((D_8006FE08_HI((g_LogicFrameCount << 6) & 0xFC0) +
                      0x100) >>
                     9) -
                    8;
            }
            if (slot->unk8 & 0x20) {
                slot->unk18 += D_8006FE08[(data->unk4 + 0xEC) & 0xFFF] >> 20;
            }
            if (flags & 1) {
                func_80013224(i, slot);
            }
        }
        switch (D_800774D8) {
        case 1:
            g_CurDrawEnv->draw.isbg = 1;
            g_CurDrawEnv->draw.r0 = 0xC8;
            g_CurDrawEnv->draw.g0 = 0x96;
            g_CurDrawEnv->draw.b0 = 0x8C;
            break;
        case 2:
            g_CurDrawEnv->draw.isbg = 1;
            g_CurDrawEnv->draw.r0 = 0;
            g_CurDrawEnv->draw.g0 = 0;
            g_CurDrawEnv->draw.b0 = 0;
            break;
        case 3:
            g_CurDrawEnv->draw.isbg = 1;
            g_CurDrawEnv->draw.r0 = 0xFF;
            g_CurDrawEnv->draw.g0 = 0xFF;
            g_CurDrawEnv->draw.b0 = 0xFF;
            break;
        default:
            switch (slot->unk4) {
            case 1:
                func_80013774(slot);
                break;
            case 2:
                func_80013CA0(slot);
                break;
            case 3:
                func_800148CC(slot);
                break;
            case 4:
                func_800143BC(slot);
                break;
            case 5:
                func_80013624(slot);
                break;
            case 6:
                func_80013328(slot);
                break;
            }
            break;
        }
    }
}
