// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"
#include "camera.h"
#include "actor.h"

// Like func_8002A2F4, over the lists D_8006E4D8 names (up to -1), for the
// objects with flag 0x40 of props.flags set and its sign bit clear, other than
// type 0x89 and not flagged 0x80 in their animation state.
Entity* func_8002A418(Entity* ent) {
    s32 best = 0x7FFFFFFF;
    Entity* found = NULL;
    Entity* other;
    VECTOR delta;
    s32 dist;
    s32 i;

    for (i = 0; D_8006E4D8[i] != -1; i++) {
        for (other = g_EntityLists[D_8006E4D8[i]]; other != NULL;
             other = other->next) {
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
            if ((data->unk4.half[0] & 0x11) || data->classId == 0x89) {
                continue;
            }
            if (!(data->props.flags & 0x40) || data->props.flags < 0) {
                continue;
            }
            if (data->pathState.flags.half[0] & 0x80) {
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
