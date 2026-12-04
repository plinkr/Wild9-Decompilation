// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"

void func_8002C65C(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    EntityData* first = data->unk3D0->data;
    EntityData* second;

    if (data->unk3D4 == NULL) {
        return;
    }
    D_80077864 = NULL;
    second = data->unk3D4->data;
    second->unk190.unk0 &= ~4;
    second->unk4.half[0] &= ~0x40;
    data->unk3D4 = NULL;
    if (!(second->unk190.unk3A & 0x10)) {
        second->unk190.unk4C[0].unk4 >>= 2;
        second->unk190.unk4C[0].unk0 >>= 2;
        second->unk190.unk4C[1].unk4 >>= 2;
        second->unk190.unk4C[1].unk0 >>= 2;
    }
    if (first->unk190.unk44 == 0xC || first->unk190.unk44 == 0x1F) {
        first->unk190.unk44 = 0x10;
    }
}
