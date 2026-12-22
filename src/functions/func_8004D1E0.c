// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "rng.h"
#include "sprite.h"
#include "particle.h"
#include "script.h"

void func_8004D1E0(Entity* ent, EntityData* data, EntityPoint* spot) {
    D_8007B350_Type* state = &D_8007B350.vars;
    s32 index;
    s32 base;
    s32 sound;
    Particle* node;

    index = RngNext() & 3;
    if (index == D_80077698) {
        index = (index + 1) & 3;
    }
    D_80077698 = index;
    // A separate `base`: the ROM adds 3 to the index before the level offset.
    base = index + 3;
    sound = base + state->unk3F0 * 4;
    func_8004F5F4(sound, 0x3FFF, SfxPanFromEntity(&data->mainThread), 1);
    node = ParticleCreate(0);
    if (node != NULL) {
        SpriteInit(node->sprite, 0x35);
        node->color.c.r = 0x40;
        node->color.c.g = 0x40;
        node->color.c.b = 0x40;
        node->x = spot->pos[0];
        node->y = spot->pos[1];
        node->z = spot->pos[2];
        node->velZ = state->unk3B8;
        if (data->props.facing == -1) {
            node->sprite->flags |= SPRITE_FLIP_X;
        }
    }
    D_8007B350.vars.unk130 = 2;
}
