// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"
#include "camera.h"

// Nearest object of list `list` in the xz plane (ApproxDist2d), skipping
// `ent`, objects more than 0xFA0000 away in y, those with flag 0x11 and those
// of the same unkA as `ent`'s unkE.
Entity* func_8002A2F4(Entity* ent, s32 list) {
    Entity* other = g_EntityLists[list];
    s32 best = 0x7FFFFFFF;
    Entity* found = NULL;
    EntityData* data = ent->data;
    u16 type = data->unkE;
    VECTOR delta;
    s32 dist;

    for (; other != NULL; other = other->next) {
        EntityData* otherData;
        s32 dy;

        if (ent == other) {
            continue;
        }
        dy = ent->matrix.t[1] - other->matrix.t[1];
        if (ABS(dy) > 0xFA0000) {
            continue;
        }
        otherData = other->data;
        if (otherData->unk4.half[0] & 0x11) {
            continue;
        }
        if (otherData->unkA == type) {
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
