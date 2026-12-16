// SPDX-License-Identifier: AGPL-3.0-or-later
// The particle module (ParticlePoolInit to ParticleFree): see particle.h.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "heap.h"
#include "sprite.h"
#include "particle.h"

Sprite* g_ParticleSprites;
s32 g_ParticleCount;
Particle* g_FreeParticles;
Particle* g_ActiveParticles;
Particle* g_ParticlePool;
s32 g_ParticlePoolSize;

void ParticlePoolInit(u32 count) {
    Particle* node;
    Particle* next;
    Sprite* sprite;
    u32 i;

    g_ParticlePool = HeapAlloc(count * sizeof(Particle));
    sprite = HeapAlloc(count * sizeof(Sprite));
    next = g_ParticlePool;
    g_ParticleSprites = sprite;
    g_ParticlePoolSize = count;
    node = NULL;
    for (i = 0; i < count; i++) {
        node = next;
        node->next = node + 1;
        node->sprite = sprite;
        // Read back from the node: `node + 1` moves the link's store below the
        // index's and the loop test.
        next = node->next;
        node->index = i;
        sprite++;
    }
    //! @bug With a count of 0 `node` is still NULL here: the store goes to
    //! address 4 (both callers pass 0x100).
    node->next = NULL;
    g_ParticleCount = 0;
    g_ActiveParticles = NULL;
    g_FreeParticles = g_ParticlePool;
}

void ParticlePoolFree(void) {
    HeapFree(g_ParticlePool);
    HeapFree(g_ParticleSprites);
    g_ParticleCount = 0;
    g_ParticlePool = NULL;
    g_FreeParticles = NULL;
    g_ActiveParticles = NULL;
}

// NULL when no node is free or the reserve (particle.h) refuses `flags`.
Particle* ParticleAlloc(s32 flags) {
    Particle* node;

    if ((g_ParticlePoolSize - g_ParticleCount < PARTICLE_RESERVE_HIGH) &&
        !(flags & PARTICLE_PRIORITY_HIGH)) {
        return NULL;
    }
    if ((g_ParticlePoolSize - g_ParticleCount < PARTICLE_RESERVE) &&
        !(flags & (PARTICLE_PRIORITY_HIGH | PARTICLE_PRIORITY))) {
        return NULL;
    }
    node = g_FreeParticles;
    if (node != NULL) {
        g_ParticleCount++;
        node->sprite = &g_ParticleSprites[node->index];
        g_FreeParticles = node->next;
        if (g_ActiveParticles != NULL) {
            g_ActiveParticles->prev = node;
        }
        node->prev = NULL;
        node->next = g_ActiveParticles;
        g_ActiveParticles = node;
    }
    return node;
}

// The position, `arg` and the sprite's sheet are the caller's to set.
Particle* ParticleCreate(s32 flags) {
    Particle* node = ParticleAlloc(flags);

    if (node != NULL) {
        node->color.c.life = 150;
        node->flags = 0;
        node->delay = 0;
        node->velX = 0;
        node->velY = 0;
        node->velZ = 0;
        node->accelX = 0;
        node->accelY = 0;
        node->accelZ = 0;
        node->scaleStep = 0;
        node->color.c.r = 128;
        node->color.c.g = 128;
        node->color.c.b = 128;
        node->color.c.step[0] = 0;
        node->color.c.step[1] = 0;
        node->color.c.step[2] = 0;
        node->rotX = 0;
        node->rotY = 0;
        node->rotZ = 0;
        node->spinX = 0;
        node->spinY = 0;
        node->spinZ = 0;
        node->update = NULL;
    }
    return node;
}

// A particle showing the sheet in g_SpriteTable slot `slot`, with a life of
// one update per frame of the sheet. `flags` is the request (particle.h) and,
// its low byte, Particle.flags. NULL when no node is granted or the slot has
// no sheet.
Particle* ParticleSpawn(s32 slot, s32* pos, s32* vel, s32 flags) {
    Particle* node = ParticleCreate(flags);

    if (node != NULL) {
        if (SpriteInit(node->sprite, slot) == 0) {
            ParticleFree(node);
            return NULL;
        }
        node->x = pos[0];
        node->y = pos[1];
        node->z = pos[2];
        node->velX = vel[0];
        node->velY = vel[1];
        node->velZ = vel[2];
        node->color.c.life = node->sprite->sheet->frameCount;
        node->flags = flags;
    }
    return node;
}

void ParticleFree(Particle* node) {
    Particle* prev;
    Particle* next;

    if (node == NULL) {
        return;
    }
    g_ParticleCount--;
    prev = node->prev;
    next = node->next;
    if (prev != NULL) {
        prev->next = next;
    }
    if (next != NULL) {
        next->prev = prev;
    }
    if (g_ActiveParticles == node) {
        g_ActiveParticles = next;
    }
    node->next = g_FreeParticles;
    g_FreeParticles = node;
}
