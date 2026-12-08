// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "path.h"

void func_8002096C(void) {
    func_8001FD54_Inst* inst = D_80077960;
    s32 i;

    for (i = 0; i < D_8007794C; i++, inst++) {
        func_80020894(
            D_8007ADA0[inst->mesh], (u16*)(g_InstanceColors + inst->unk20));
    }
}
