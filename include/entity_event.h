// SPDX-License-Identifier: AGPL-3.0-or-later

// The entity_event module (src/game/entity_event.c): event scripts, hit points
// and entity searches. EntityFireEvent runs the script an entity's VCIB record
// gives for an event, EntityApplyDamage changes its hit points, and the
// searches find the entity a script op makes its entity's target.

#ifndef WILD9_ENTITY_EVENT_H
#define WILD9_ENTITY_EVENT_H

#include "types.h"
#include "decomp.h"

// The events of EntityFireEvent besides the BOX_* types of a collision. The
// script runner (EntityListsRunScripts) fires ENTITY_EVENT_DEATH on an
// ENTITY_DEAD entity every frame, and the trigger spawner (SpawnPointsUpdate)
// fires ENTITY_EVENT_REMOVE on an entity it created, once it has ENTITY_REMOVE,
// before freeing it.
#define ENTITY_EVENT_DEATH 7
#define ENTITY_EVENT_REMOVE 8

void EntityFireEvent(EntityData* data, s32 event);
s32 EntityApplyDamage(EntityData* data, s32 amount);
Entity* EntityFindNearest(Entity* ent, s32 list, s32 classId, s32 variant);
Entity* EntityFindNearestOfClass(Entity* ent, s32 classId, s32 variant);
Entity* EntityFindNearestInList(Entity* ent, s32 list);
Entity* EntityFindNearestEnemy(Entity* ent);
Entity* EntityFindNearestInListOfClass(
    Entity* ent, s32 list, s32 classId, s32 variant);
Entity* EntityFindNearest3d(s32 list, s32 classId, s32 variant, Entity* ent);
Entity* EntityFindRandom(s32 list, s32 classId, s32 variant);
Entity* EntityListFindClass(s32 list, s32 classId, s32 variant);

#endif
