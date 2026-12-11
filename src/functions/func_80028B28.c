// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

VcibRecord* func_80028B28(u32 type, u32 index) {
    ActorClass* ent;

    if (type < 0xF0) {
        ent = D_8007CDD8[type];
        if (ent != NULL && index < ent->vcibCount) {
            return &ent->vcib[index];
        }
    }
    D_80077558++;
    return NULL;
}
