// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"
#include "solid.h"
#include "actor.h"

// Nearest object to `ent` (ApproxDist3d on the 3D offset) in list `list`, or
// in every list when `list` is -1, matching `classId` and `variant` unless
// they are negative.
Entity* func_8002A6EC(s32 list, s32 classId, s32 variant, Entity* ent) {
    s32 best = 0x7FFFFFFF;
    Entity* found = NULL;
    Entity* other;
    VECTOR delta;
    s32 dist;
    s32 i;
    s32 end;

    if (list == -1) {
        i = 0;
        end = ENTITY_LIST_COUNT;
    } else {
        i = list;
        end = list + 1;
    }
    for (; i < end; i++) {
        for (other = g_EntityLists[i]; other != NULL; other = other->next) {
            EntityData* data = other->data;

            if (classId >= 0 && data->classId != classId) {
                continue;
            }
            if (variant >= 0 && variant != data->variant) {
                continue;
            }
            delta.vx = other->matrix.t[0] - ent->matrix.t[0];
            delta.vy = other->matrix.t[1] - ent->matrix.t[1];
            delta.vz = other->matrix.t[2] - ent->matrix.t[2];
            dist = ApproxDist3d(&delta);
            if (dist < best) {
                best = dist;
                found = other;
            }
        }
    }
    return found;
}
