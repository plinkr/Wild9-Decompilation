// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

void* func_8001AB20(void* prim, func_8001AB20_Model* model, s32 arg2) {
    D_8007783C++;
    if (D_8007B350.vars.unk32C & 2) {
        func_8001BE00(&model->unk1C, &model->unk24, 7);
    }
    D_80077800 += model->unkA;
    D_80077818++;
    if (model->unk8 & 0x2000) {
        if (!(D_8007B350.vars.unk32C & 0x18)) {
            return func_8001A614(prim, model, arg2);
        } else if (D_8007B350.vars.unk32C & 8) {
            return func_800239E0(prim, model, arg2);
        } else {
            return func_80023E3C(prim, model, arg2);
        }
    }
    return prim;
}
