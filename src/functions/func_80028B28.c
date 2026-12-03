// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

func_80028B98_Rec* func_80028B28(u32 type, u32 index) {
    D_8007CDD8_Ent* ent;

    if (type < 0xF0) {
        ent = D_8007CDD8[type];
        if (ent != NULL && index < ent->vcibCount) {
            return &ent->vcib[index];
        }
    }
    D_80077558++;
    return NULL;
}
