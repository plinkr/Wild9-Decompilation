// SPDX-License-Identifier: AGPL-3.0-or-later

// The particle module (src/game/particle.c): the pool of particles (Particle,
// in decomp.h), each with its own sprite, and its free and active lists.

#ifndef WILD9_PARTICLE_H
#define WILD9_PARTICLE_H

#include "types.h"
#include "decomp.h"

// Request flags of ParticleAlloc. They share ParticleSpawn's `flags`, whose
// low byte becomes Particle.flags, with the PARTICLE_* of decomp.h. With fewer
// than PARTICLE_RESERVE nodes free a request needs either priority, with
// fewer than PARTICLE_RESERVE_HIGH it needs PARTICLE_PRIORITY_HIGH.
#define PARTICLE_PRIORITY_HIGH 0x80
#define PARTICLE_PRIORITY 0x100
#define PARTICLE_RESERVE_HIGH 24
#define PARTICLE_RESERVE 50

// The number of particles in use, and the head of their list (linked both
// ways).
extern s32 g_ParticleCount;
extern Particle* g_ActiveParticles;

void ParticlePoolInit(u32 count);
void ParticlePoolFree(void);
Particle* ParticleAlloc(s32 flags);
Particle* ParticleCreate(s32 flags);
Particle* ParticleSpawn(s32 slot, s32* pos, s32* vel, s32 flags);
void ParticleFree(Particle* node);

#endif
