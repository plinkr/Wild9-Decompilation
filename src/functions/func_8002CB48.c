// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "solid.h"

void func_8002CB48(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    EntityData* data = ent->data;
    EntityData* other = data->contact->data;
    s32 value;
    s32 high;
    s32 low;

    switch (ctx->unk8[8]) {
    case 0:
    case 1:
        EntitySolidFlat(ent, data->contact);
        break;

    case 2:
        if (data->props.flags & 0x200) {
            value = D_8006FE08[data->pathState.slope & 0xFFF];
            high = value >> 16;
            low = (s16)value;
            data->props.velocity[0].speed += high * 150;
            data->props.velocity[1].speed = -(low * 300);
            other->props.velocity[1].speed = -(low * 600);
            other->props.velocity[0].speed += high * 400;
        } else {
            data->props.velocity[1].speed = -300 * 4096;
            other->props.velocity[1].speed = -600 * 4096;
        }
        break;
    }
}
