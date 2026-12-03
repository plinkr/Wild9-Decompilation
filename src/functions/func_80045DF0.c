// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"

func_80045DF0_Rec* func_80045DF0(void) {
    func_80045DF0_Rec* rec;

    do {
        rec = (func_80045DF0_Rec*)(D_80077BA0[D_800777BC++] + D_80077884);
        if (D_80077BA0[D_800777BC] == 0) {
            if (D_80077970[D_80077A3C] == 0) {
                D_80077A3C = 0;
            }
            D_800777BC = 0;
            D_80077BA0 = (s32*)(D_80077970[D_80077A3C++] + D_80077884);
        }
        if (rec->unk2 == 0) {
            D_80077850 = rec;
        }
    } while (rec->unk2 == 0 && D_800778CC == 0);
    if (D_800779D4 == 1 && rec->unk0 > 300) {
        if (D_80077840 == 0) {
            D_80077840 = 10;
        }
        if (D_80077840 != 2) {
            rec = D_80077850 + 1;
            if (D_80077840 > 2) {
                D_80077840--;
            }
        } else {
            rec = D_80077850;
            D_80077840 = 1;
        }
    }
    if (rec->unkC >= 0 || rec->unk0 < 300) {
        D_80077A2C = 0;
    } else {
        D_80077A2C++;
    }
    return rec;
}
