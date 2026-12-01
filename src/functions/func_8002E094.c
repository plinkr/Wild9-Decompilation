// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8002E094(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;

    D_8007B350.unk3E0 += 10 + ((data->unk25E & 0x7FF) >> 6);
}
