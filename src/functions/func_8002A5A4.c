// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"
#include "camera.h"

// Like func_8002A2F4, for the objects of list `list` whose data has type
// `type` and, unless `subtype` is negative, that subtype.
Entity* func_8002A5A4(Entity* ent, s32 list, s32 type, s32 subtype) {
    s32 best = 0x7FFFFFFF;
    Entity* found = NULL;
    Entity* other;
    VECTOR delta;
    s32 dist;

    for (other = g_EntityLists[list]; other != NULL; other = other->next) {
        EntityData* data;
        s32 dy;

        if (ent == other) {
            continue;
        }
        dy = ent->matrix.t[1] - other->matrix.t[1];
        if (ABS(dy) > 0xFA0000) {
            continue;
        }
        data = other->data;
        if (data->unkA != type || (data->unk4.half[0] & 0x11)) {
            continue;
        }
        if (subtype >= 0 && subtype != data->unk9) {
            continue;
        }
        delta.vx = other->matrix.t[0] - ent->matrix.t[0];
        delta.vz = other->matrix.t[2] - ent->matrix.t[2];
        dist = ApproxDist2d(delta.vx, delta.vz);
        if (dist < best) {
            best = dist;
            found = other;
        }
    }
    return found;
}
