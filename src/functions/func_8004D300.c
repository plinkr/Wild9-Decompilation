// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "sprite.h"
#include "particle.h"

void func_8004D300(Entity* ent, EntityData* data, EntityPoint* spot) {
    Particle* node;

    node = ParticleCreate(0);
    if (node != NULL) {
        SpriteInit(node->sprite, 3);
        node->x = spot->pos[0];
        node->y = spot->pos[1];
        node->z = spot->pos[2];
        if (data->props.facing == -1) {
            node->sprite->flags |= SPRITE_FLIP_X;
        }
    }
}
