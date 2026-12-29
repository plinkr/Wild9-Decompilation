// SPDX-License-Identifier: AGPL-3.0-or-later

// The entity_point module (src/game/entity_point.c): the effects of the frame
// points (EntityPoint, in decomp.h). The id of a point picks its handler from
// g_PointHandlers, and an animation clip starts an effect by having the point
// in some of its frames. EntityListsRunPoints runs them once per logic frame,
// after CollisionAddModelBoxes has placed the points.

#ifndef WILD9_ENTITY_POINT_H
#define WILD9_ENTITY_POINT_H

#include "decomp.h"

typedef void (*PointHandler)(Entity* ent, EntityData* data, EntityPoint* spot);

#define POINT_HANDLER_COUNT 76

// Ids that code looks up by number. What an id marks depends on the class and,
// for WEX, on the level.
enum {
    // The beast's two feet in level 9 (class WEX), each in the frames where it
    // comes down.
    POINT_RIDE_BEAST_STEP_A = 0x8,
    POINT_RIDE_BEAST_STEP_B = 0x9,
    POINT_RIG_BEAM = 0x9, // where the beam starts, on WEX in the Rig's levels
    // The same two of level 9's enemy (class DBADDIE).
    POINT_RIDE_ENEMY_STEP_A = 0x18,
    POINT_RIDE_ENEMY_STEP_B = 0x19
};

// PROPGUY, the only class whose clips have point 0x27 (PointGroundBolt): index
// of EntityData.unk160.
enum {
    // How far ahead of him the bolt meets the ground: his script sweeps it from
    // 500 up to 3500 as he attacks. Otherwise it is that script's flag, 0 to
    // stop holding his height.
    PROPGUY_VAR_BOLT_DISTANCE = 0
};

// The first of the four sounds of a step: of class BEAST, and on surface 0
// (each vars.footstepSurface has the four after those of the one before).
enum { SOUND_FOOTSTEP = 3, SOUND_BEAST_STEP = 130 };

extern PointHandler g_PointHandlers[POINT_HANDLER_COUNT];

void PointNone(Entity* ent, EntityData* data, EntityPoint* spot);
void PointExplosion(Entity* ent, EntityData* data, EntityPoint* spot);
void PointBeastStep(Entity* ent, EntityData* data, EntityPoint* spot);
void PointFootstep(Entity* ent, EntityData* data, EntityPoint* spot);
void PointWhitePuff(Entity* ent, EntityData* data, EntityPoint* spot);
void PointGreenBurst(Entity* ent, EntityData* data, EntityPoint* spot);
void PointRigBeamSpark(Entity* ent, EntityData* data, EntityPoint* spot);
void func_8004D590(Entity* ent, EntityData* data, EntityPoint* spot);
void PointFireMissile(Entity* ent, EntityData* data, EntityPoint* spot);
void PointExhaust(Entity* ent, EntityData* data, EntityPoint* spot);
void PointDustSparse(Entity* ent, EntityData* data, EntityPoint* spot);
void PointPuffRising(Entity* ent, EntityData* data, EntityPoint* spot);
void PointExplosionRising(Entity* ent, EntityData* data, EntityPoint* spot);
void PointPuffFalling(Entity* ent, EntityData* data, EntityPoint* spot);
void PointDust(Entity* ent, EntityData* data, EntityPoint* spot);
void PointFireball(Entity* ent, EntityData* data, EntityPoint* spot);
void func_8004DADC(Entity* ent, EntityData* data, EntityPoint* spot);
void PointBurstSmall(Entity* ent, EntityData* data, EntityPoint* spot);
void PointBurstLarge(Entity* ent, EntityData* data, EntityPoint* spot);
void PointShakeSmall(Entity* ent, EntityData* data, EntityPoint* spot);
void PointShakeMedium(Entity* ent, EntityData* data, EntityPoint* spot);
void PointShakeLarge(Entity* ent, EntityData* data, EntityPoint* spot);
void PointBoltStart(Entity* ent, EntityData* data, EntityPoint* spot);
void PointBoltEnd(Entity* ent, EntityData* data, EntityPoint* spot);
void PointRedGlow(Entity* ent, EntityData* data, EntityPoint* spot);
void PointBlueSpark(Entity* ent, EntityData* data, EntityPoint* spot);
void PointSetAnchor(Entity* ent, EntityData* data, EntityPoint* spot);
void PointGroundBolt(Entity* ent, EntityData* data, EntityPoint* spot);
void func_8004E27C(Entity* ent, EntityData* data, EntityPoint* spot);
void func_8004E284(Entity* ent, EntityData* data, EntityPoint* spot);
void func_8004E28C(Entity* ent, EntityData* data, EntityPoint* spot);
void PointGlowFalling(Entity* ent, EntityData* data, EntityPoint* spot);
void PointBoltToPlayerTop(Entity* ent, EntityData* data, EntityPoint* spot);
void PointBoltToPlayerMiddle(Entity* ent, EntityData* data, EntityPoint* spot);
void PointBoltToPlayerFeet(Entity* ent, EntityData* data, EntityPoint* spot);
void PointGlowOutward(Entity* ent, EntityData* data, EntityPoint* spot);
void PointSmokeJet(Entity* ent, EntityData* data, EntityPoint* spot);
void PointGlowSpray(Entity* ent, EntityData* data, EntityPoint* spot);
void PointGlowAlongX(Entity* ent, EntityData* data, EntityPoint* spot);
void PointLgmOrbit(Entity* ent, EntityData* data, EntityPoint* spot);
void EntityListsRunPoints(void);

#endif
