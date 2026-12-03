// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

// Like func_8002A2F4, for the objects of list `list` whose data has type
// `type` and, unless `subtype` is negative, that subtype.
Entity* func_8002A5A4(Entity* ent, s32 list, s32 type, s32 subtype) {
    s32 best = 0x7FFFFFFF;
    Entity* found = NULL;
    Entity* other;
    VECTOR delta;
    s32 dist;

    for (other = D_80081218[list]; other != NULL; other = other->next) {
        EntityData* data;
        s32 dy;

        if (ent == other) {
            continue;
        }
        dy = ent->unk18.t[1] - other->unk18.t[1];
        if ((dy >= 0 ? dy : -dy) > 0xFA0000) {
            continue;
        }
        data = other->data;
        if (data->unkA != type || (data->unk4.half[0] & 0x11)) {
            continue;
        }
        if (subtype >= 0 && subtype != data->unk9) {
            continue;
        }
        delta.vx = other->unk18.t[0] - ent->unk18.t[0];
        delta.vz = other->unk18.t[2] - ent->unk18.t[2];
        dist = func_80022870(delta.vx, delta.vz);
        if (dist < best) {
            best = dist;
            found = other;
        }
    }
    return found;
}
