// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "world.h"

s32 func_80039B80(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    EntityData* data;
    s32 flags;
    s16 value;
    Entity* target;
    Entity* source;
    EntityData* other;

    flags = func_8003BE8C_inline();
    value = func_8003BF24_inline();
    target = ScriptSelectEntity(ent, flags & 0x7F);
    if (target == NULL) {
        return 1;
    }
    data = target->data;
    if (flags & 0x80) {
        func_8002A0A8(data, -value);
        return 1;
    }
    source = ScriptSelectEntity(ent, value);
    if (source == NULL) {
        return 1;
    }
    other = source->data;
    func_8002A0A8(data, -other->props.unk34);
    return 1;
}
