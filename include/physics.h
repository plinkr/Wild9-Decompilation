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

// One surface of s_SurfacePhysics. PhysicsVelocityPath interpolates by the
// path angle EntityData.unk2CC.unk36 between `unk0` (at 0) and `unk4` (at
// 0x200) for the acceleration factor, and between `unk8` and `unkC` for the
// friction factor (16.16); `hook` runs every frame while props flag 0x800 is
// set.
typedef struct {
    s32 unk0;                       /* 0x00 */
    s32 unk4;                       /* 0x04 */
    s32 unk8;                       /* 0x08 */
    s32 unkC;                       /* 0x0C */
    void (*hook)(EntityData* data); /* 0x10 */
} SurfacePhysics;

extern s32 g_Gravity;

void RotAxisInit(RotAxis* rec);
void EntityPropsInit(EntityProps* obj);
void EntityInitFromVcib(EntityProps* obj, VcibRecord* rec);
void RotAxisStep(RotAxis* rec);
void EntityPropsTick(Entity* ent);
void EntityListsPropsTick(void);
void func_8001719C(EntityData* data, s32 delta, s32 limit);
void func_800171E8(EntityData* data);
void func_80017224(EntityData* data);
void PhysicsVelocityFree(EntityData* data);
void PhysicsVelocityPath(EntityData* obj);
void EntityUpdateVelocity(Entity* ent);
void EntityListsUpdateVelocity(void);
s32 Approach(s32 value, s32 target, s32 step);
s32 ClampAbs(s32 value, s32 limit);

#endif
