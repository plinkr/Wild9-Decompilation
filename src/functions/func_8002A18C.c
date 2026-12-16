// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"
#include "camera.h"
#include "actor.h"

// Like func_8002A5A4, over every list.
Entity* func_8002A18C(Entity* ent, s32 classId, s32 variant) {
    s32 best = 0x7FFFFFFF;
    Entity* found = NULL;
    Entity* other;
    VECTOR delta;
    s32 dist;
    s32 i;

    for (i = 0; i < ENTITY_LIST_COUNT; i++) {
        for (other = g_EntityLists[i]; other != NULL; other = other->next) {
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
            if ((data->unk4.half[0] & 0x11) || data->classId != classId) {
                continue;
            }
            if (variant >= 0 && variant != data->variant) {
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
    }
    return found;
}
