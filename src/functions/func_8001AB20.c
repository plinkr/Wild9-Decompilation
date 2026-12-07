// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"
#include "lines.h"

void* func_8001AB20(void* prim, D_80077968_Node* model, u8* mrg) {
    D_8007783C++;
    if (D_8007B350.vars.unk32C & 2) {
        DrawBox(&model->unk1C, &model->unk24, 7);
    }
    D_80077800 += model->unkA;
    D_80077818++;
    if (model->unk8 & 0x2000) {
        if (!(D_8007B350.vars.unk32C & 0x18)) {
            return func_8001A614(prim, model, mrg);
        } else if (D_8007B350.vars.unk32C & 8) {
            return func_800239E0(prim, model, mrg);
        } else {
            return func_80023E3C(prim, model, mrg);
        }
    }
    return prim;
}
