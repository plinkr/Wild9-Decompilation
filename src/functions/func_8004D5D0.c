// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "path.h"
#include "particle.h"
#include "actor.h"

void func_8004D5D0(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    EntityData* other;

    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    ParticleSpawn(1, spot->pos, vel, data->props.facing == -1);
    ent = ActorCreate(0x11, 1);
    if (ent != NULL) {
        other = ent->data;
        PathStateCopy(&data->pathState, &other->pathState);
        other->pathState.x = spot->pos[0];
        other->pathState.y = spot->pos[1];
        other->pathState.z = spot->pos[2];
        other->props.facing = data->props.facing;
        if (other->props.facing == -1) {
            other->props.facingAngle = -0x800;
        } else {
            other->props.facingAngle = 0;
        }
    }
}
