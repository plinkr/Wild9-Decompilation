// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"

// Spawns an object of `type` and `subtype` (func_80028B98) at the position
// of `parent`, with its unk45, flag 0x80 and animation state (unk2CC).
Entity* func_80028F50(Entity* parent, s32 type, s32 subtype) {
    EntityData* parentData = parent->data;
    Entity* ent = func_80028B98(type, subtype);

    if (ent != NULL) {
        EntityData* data = ent->data;

        data->props.unk45 = parentData->props.unk45;
        if (data->props.unk45 == 1) {
            data->props.unkB0 = 0;
            data->props.unk46 = 0;
        } else {
            data->props.unkB0 = -0x800;
            data->props.unk46 = -0x800;
        }
        data->props.flags &= ~0x80;
        data->props.flags |= parentData->props.flags & 0x80;
        func_80018A28(&parentData->unk2CC, &data->unk2CC);
        ent->unk18.t[0] = parent->unk18.t[0];
        ent->unk18.t[1] = parent->unk18.t[1];
        ent->unk18.t[2] = parent->unk18.t[2];
        data->unk3D0 = parent;
    }
    return ent;
}
