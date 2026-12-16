// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "actor.h"

void func_8002D0A4(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    EntityData* data = ent->data;
    D_8006E524_Entry* entry;
    s32* words;

    ctx->unk8[4] = 0;
    entry = &D_8006E524[data->unk160[0]];
    words = D_8007B350.words;
    D_80077760 = NULL;
    if (words[entry->unk2] == 0) {
        return;
    }
    D_80077760 = ActorCreateAtParent(ent, entry->unk0, 0);
    if (D_80077760 == NULL) {
        return;
    }
    ctx->unk8[4] = 1;
    D_8007B350.vars.unk4F8 = data->unk160[0];
    words[entry->unk2]--;
    if (words[entry->unk2] == 0) {
        func_8002CFAC(data, -1);
    }
}
