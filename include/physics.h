// SPDX-License-Identifier: AGPL-3.0-or-later

// The physics module (src/game/physics.c): an entity's props block
// (EntityData.props, filled from its VCIB record), its rotation axes and
// velocity, and the surface table of the path physics.

#ifndef WILD9_PHYSICS_H
#define WILD9_PHYSICS_H

#include "types.h"
#include "decomp.h"

// Surfaces of a path frame, in the order of main's s_SurfaceNames: the index
// of s_SurfacePhysics.
#define SURFACE_DEATH_FALL 9
#define SURFACE_AIR 10
#define SURFACE_COUNT 11

// One surface of s_SurfacePhysics. PhysicsVelocityPath interpolates the
// acceleration and friction factors (16.16) by the path's slope in the
// entity's facing (props.slope), from level ground to a slope of 0x200;
// `hook` runs every frame while props flag 0x800 is set.
typedef struct {
    s32 accel;                      /* 0x00 */
    s32 accelSlope;                 /* 0x04 */
    s32 friction;                   /* 0x08 */
    s32 frictionSlope;              /* 0x0C */
    void (*hook)(EntityData* data); /* 0x10 */
} SurfacePhysics;

extern s32 g_Gravity;

void RotAxisInit(RotAxis* rec);
void EntityPropsInit(EntityProps* obj);
void EntityInitFromVcib(EntityProps* obj, VcibRecord* rec);
void RotAxisStep(RotAxis* rec);
void EntityPropsTick(Entity* ent);
void EntityListsPropsTick(void);
void PhysicsPushX(EntityData* data, s32 delta, s32 limit);
void SurfaceSlopePush(EntityData* data);
void SurfaceSlide(EntityData* data);
void PhysicsVelocityFree(EntityData* data);
void PhysicsVelocityPath(EntityData* obj);
void EntityUpdateVelocity(Entity* ent);
void EntityListsUpdateVelocity(void);
s32 Approach(s32 value, s32 target, s32 step);
s32 ClampAbs(s32 value, s32 limit);

#endif
