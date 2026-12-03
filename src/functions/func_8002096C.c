// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8002096C(void) {
    func_8001FD54_Inst* inst = D_80077960;
    s32 i;

    for (i = 0; i < D_8007794C; i++, inst++) {
        func_80020894(D_8007ADA0[inst->mesh], (u16*)(D_80077A24 + inst->unk20));
    }
}
