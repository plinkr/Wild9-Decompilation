// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80037784(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    D_80077B14_Node* node;

    switch (func_8003BE8C_inline()) {
    case 0:
        ent->unkC.half[1] = 5;
        if (ent->sprite != NULL) {
            func_80027C48(ent->sprite);
            ent->sprite = NULL;
        }
        break;
    case 1:
        if (ent->sprite != NULL) {
            ent->unkC.half[1] = 4;
        } else {
            node = func_80027AD8(0x80);
            if (node != NULL) {
                node->unkA |= 1;
                ent->unkC.half[1] = 4;
                ent->sprite = node;
            }
        }
        break;
    }
    return 1;
}
