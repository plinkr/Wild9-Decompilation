// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"

void func_8002C65C(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    EntityData* first = data->parent->data;
    EntityData* second;

    if (data->held == NULL) {
        return;
    }
    D_80077864 = NULL;
    second = data->held->data;
    second->props.flags &= ~4;
    second->unk4.half[0] &= ~0x40;
    data->held = NULL;
    if (!(second->props.unk3A & 0x10)) {
        second->props.velocity[0].targetSpeed >>= 2;
        second->props.velocity[0].speed >>= 2;
        second->props.velocity[1].targetSpeed >>= 2;
        second->props.velocity[1].speed >>= 2;
    }
    if (first->props.unk44 == 0xC || first->props.unk44 == 0x1F) {
        first->props.unk44 = 0x10;
    }
}
