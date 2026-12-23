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
