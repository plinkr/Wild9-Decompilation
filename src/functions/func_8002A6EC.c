// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

// Nearest object to `ent` (func_80027CA8 on the 3D offset) in list `list`, or
// in all 15 lists when `list` is -1, matching `type` and `subtype` unless
// they are negative.
Entity* func_8002A6EC(s32 list, s32 type, s32 subtype, Entity* ent) {
    s32 best = 0x7FFFFFFF;
    Entity* found = NULL;
    Entity* other;
    VECTOR delta;
    s32 dist;
    s32 i;
    s32 end;

    if (list == -1) {
        i = 0;
        end = 15;
    } else {
        i = list;
        end = list + 1;
    }
    for (; i < end; i++) {
        for (other = g_EntityLists[i]; other != NULL; other = other->next) {
            EntityData* data = other->data;

            if (type >= 0 && data->unkA != type) {
                continue;
            }
            if (subtype >= 0 && subtype != data->unk9) {
                continue;
            }
            delta.vx = other->matrix.t[0] - ent->matrix.t[0];
            delta.vy = other->matrix.t[1] - ent->matrix.t[1];
            delta.vz = other->matrix.t[2] - ent->matrix.t[2];
            dist = func_80027CA8(&delta);
            if (dist < best) {
                best = dist;
                found = other;
            }
        }
    }
    return found;
}
