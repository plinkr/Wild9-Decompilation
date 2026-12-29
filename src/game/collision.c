// SPDX-License-Identifier: AGPL-3.0-or-later
// The collision module (CollisionPass to AabbOverlap): see collision.h.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "world.h"
#include "actor.h"
#include "collision.h"
#include "entity_event.h"
#include "script_native.h"

void CollisionPass(void) {
    CollisionTestLists(BOX_ATTACK, LIST_PLAYER, BOX_TOUCH, LIST_ENEMY);
    CollisionTestLists(BOX_ATTACK, LIST_PLAYER, BOX_HURT, LIST_ENEMY);
    CollisionTestLists(BOX_ATTACK, LIST_ENEMY, BOX_TOUCH, LIST_PLAYER);
    CollisionTestLists(BOX_ATTACK, LIST_ENEMY, BOX_HURT, LIST_PLAYER);
    CollisionTestLists(BOX_TOUCH, LIST_ENEMY, BOX_BODY, LIST_PLAYER);
    CollisionTestLists(BOX_ATTACK, LIST_PLAYER, BOX_TOUCH, LIST_SPAWNER);
    CollisionTestLists(BOX_ATTACK, LIST_PLAYER, BOX_HURT, LIST_SPAWNER);
    CollisionTestLists(BOX_ATTACK, LIST_SPAWNER, BOX_TOUCH, LIST_PLAYER);
    CollisionTestLists(BOX_ATTACK, LIST_SPAWNER, BOX_HURT, LIST_PLAYER);
    CollisionTestLists(BOX_TOUCH, LIST_SPAWNER, BOX_BODY, LIST_PLAYER);
    CollisionTestLists(BOX_ATTACK, LIST_PLAYER, BOX_TOUCH, 4);
    CollisionTestLists(BOX_ATTACK, LIST_PLAYER, BOX_HURT, 4);
    CollisionTestLists(BOX_ATTACK, 4, BOX_TOUCH, LIST_PLAYER);
    CollisionTestLists(BOX_ATTACK, 4, BOX_HURT, LIST_PLAYER);
    CollisionTestLists(BOX_TOUCH, 4, BOX_BODY, LIST_PLAYER);
    CollisionTestLists(BOX_ATTACK, LIST_PLAYER, BOX_TOUCH, 5);
    CollisionTestLists(BOX_ATTACK, LIST_PLAYER, BOX_HURT, 5);
    CollisionTestLists(BOX_ATTACK, 5, BOX_TOUCH, LIST_PLAYER);
    CollisionTestLists(BOX_ATTACK, 5, BOX_HURT, LIST_PLAYER);
    CollisionTestLists(BOX_TOUCH, 5, BOX_BODY, LIST_PLAYER);
    CollisionTestLists(BOX_ATTACK, LIST_ENEMY_ATTACK, BOX_TOUCH, LIST_PLAYER);
    CollisionTestLists(BOX_ATTACK, LIST_ENEMY_ATTACK, BOX_HURT, LIST_PLAYER);
    CollisionTestLists(BOX_TOUCH, LIST_TOUCH_PLAYER, BOX_BODY, LIST_PLAYER);
    CollisionTestLists(BOX_TOUCH, LIST_TOUCH_ALL, BOX_BODY, LIST_PLAYER);
    CollisionTestLists(BOX_ATTACK, LIST_ALLY, BOX_TOUCH, LIST_ENEMY);
    CollisionTestLists(BOX_ATTACK, LIST_ALLY, BOX_HURT, LIST_ENEMY);
    CollisionTestLists(BOX_ATTACK, LIST_ENEMY, BOX_TOUCH, LIST_ALLY);
    CollisionTestLists(BOX_ATTACK, LIST_ENEMY, BOX_HURT, LIST_ALLY);
    CollisionTestLists(BOX_TOUCH, LIST_ENEMY, BOX_BODY, LIST_ALLY);
    CollisionTestLists(BOX_ATTACK, LIST_ALLY, BOX_TOUCH, LIST_SPAWNER);
    CollisionTestLists(BOX_ATTACK, LIST_ALLY, BOX_HURT, LIST_SPAWNER);
    CollisionTestLists(BOX_ATTACK, LIST_SPAWNER, BOX_TOUCH, LIST_ALLY);
    CollisionTestLists(BOX_ATTACK, LIST_SPAWNER, BOX_HURT, LIST_ALLY);
    CollisionTestLists(BOX_TOUCH, LIST_SPAWNER, BOX_BODY, LIST_ALLY);
    CollisionTestLists(BOX_ATTACK, LIST_ALLY, BOX_TOUCH, 4);
    CollisionTestLists(BOX_ATTACK, LIST_ALLY, BOX_HURT, 4);
    CollisionTestLists(BOX_ATTACK, 4, BOX_TOUCH, LIST_ALLY);
    CollisionTestLists(BOX_ATTACK, 4, BOX_HURT, LIST_ALLY);
    CollisionTestLists(BOX_TOUCH, 4, BOX_BODY, LIST_ALLY);
    CollisionTestLists(BOX_ATTACK, LIST_ALLY, BOX_TOUCH, 5);
    CollisionTestLists(BOX_ATTACK, LIST_ALLY, BOX_HURT, 5);
    CollisionTestLists(BOX_ATTACK, 5, BOX_TOUCH, LIST_ALLY);
    CollisionTestLists(BOX_ATTACK, 5, BOX_HURT, LIST_ALLY);
    CollisionTestLists(BOX_TOUCH, 5, BOX_BODY, LIST_ALLY);
    CollisionTestLists(BOX_ATTACK, LIST_ENEMY_ATTACK, BOX_TOUCH, LIST_ALLY);
    CollisionTestLists(BOX_ATTACK, LIST_ENEMY_ATTACK, BOX_HURT, LIST_ALLY);
    CollisionTestLists(BOX_TOUCH, LIST_TOUCH_ALLY, BOX_BODY, LIST_ALLY);
    CollisionTestLists(BOX_TOUCH, LIST_TOUCH_ALL, BOX_BODY, LIST_ALLY);
    CollisionTestLists(BOX_ATTACK, LIST_ENEMY, BOX_TOUCH, LIST_SPAWNER);
    CollisionTestLists(BOX_ATTACK, LIST_ENEMY, BOX_HURT, LIST_SPAWNER);
    CollisionTestLists(BOX_ATTACK, LIST_SPAWNER, BOX_TOUCH, LIST_ENEMY);
    CollisionTestLists(BOX_ATTACK, LIST_SPAWNER, BOX_HURT, LIST_ENEMY);
    CollisionTestLists(BOX_TOUCH, LIST_SPAWNER, BOX_BODY, LIST_ENEMY);
    CollisionTestLists(BOX_ATTACK, LIST_ENEMY, BOX_TOUCH, 4);
    CollisionTestLists(BOX_ATTACK, LIST_ENEMY, BOX_HURT, 4);
    CollisionTestLists(BOX_ATTACK, 4, BOX_TOUCH, LIST_ENEMY);
    CollisionTestLists(BOX_ATTACK, 4, BOX_HURT, LIST_ENEMY);
    CollisionTestLists(BOX_TOUCH, 4, BOX_BODY, LIST_ENEMY);
    CollisionTestLists(BOX_ATTACK, LIST_ENEMY, BOX_TOUCH, 5);
    CollisionTestLists(BOX_ATTACK, LIST_ENEMY, BOX_HURT, 5);
    CollisionTestLists(BOX_ATTACK, 5, BOX_TOUCH, LIST_ENEMY);
    CollisionTestLists(BOX_ATTACK, 5, BOX_HURT, LIST_ENEMY);
    CollisionTestLists(BOX_TOUCH, 5, BOX_BODY, LIST_ENEMY);
    CollisionTestLists(BOX_ATTACK, LIST_PLAYER_ATTACK, BOX_TOUCH, LIST_ENEMY);
    CollisionTestLists(BOX_ATTACK, LIST_PLAYER_ATTACK, BOX_HURT, LIST_ENEMY);
    CollisionTestLists(BOX_TOUCH, LIST_TOUCH_ENEMY, BOX_BODY, LIST_ENEMY);
    CollisionTestLists(BOX_TOUCH, LIST_TOUCH_ALL, BOX_BODY, LIST_ENEMY);
    CollisionTestLists(BOX_ATTACK, LIST_SPAWNER, BOX_TOUCH, LIST_SPAWNER);
    CollisionTestLists(BOX_ATTACK, LIST_SPAWNER, BOX_HURT, LIST_SPAWNER);
    CollisionTestLists(BOX_TOUCH, LIST_SPAWNER, BOX_BODY, LIST_SPAWNER);
    CollisionTestLists(BOX_ATTACK, LIST_SPAWNER, BOX_TOUCH, 4);
    CollisionTestLists(BOX_ATTACK, LIST_SPAWNER, BOX_HURT, 4);
    CollisionTestLists(BOX_ATTACK, 4, BOX_TOUCH, LIST_SPAWNER);
    CollisionTestLists(BOX_ATTACK, 4, BOX_HURT, LIST_SPAWNER);
    CollisionTestLists(BOX_TOUCH, 4, BOX_BODY, LIST_SPAWNER);
    CollisionTestLists(BOX_ATTACK, LIST_SPAWNER, BOX_TOUCH, 5);
    CollisionTestLists(BOX_ATTACK, LIST_SPAWNER, BOX_HURT, 5);
    CollisionTestLists(BOX_ATTACK, 5, BOX_TOUCH, LIST_SPAWNER);
    CollisionTestLists(BOX_ATTACK, 5, BOX_HURT, LIST_SPAWNER);
    CollisionTestLists(BOX_TOUCH, 5, BOX_BODY, LIST_SPAWNER);
    CollisionTestLists(BOX_ATTACK, LIST_PLAYER_ATTACK, BOX_TOUCH, LIST_SPAWNER);
    CollisionTestLists(BOX_ATTACK, LIST_PLAYER_ATTACK, BOX_HURT, LIST_SPAWNER);
    CollisionTestLists(BOX_TOUCH, LIST_TOUCH_ENEMY, BOX_BODY, LIST_SPAWNER);
    CollisionTestLists(BOX_TOUCH, LIST_TOUCH_ALL, BOX_BODY, LIST_SPAWNER);
    CollisionTestLists(BOX_ATTACK, 4, BOX_TOUCH, 5);
    CollisionTestLists(BOX_ATTACK, 4, BOX_HURT, 5);
    CollisionTestLists(BOX_ATTACK, 5, BOX_TOUCH, 4);
    CollisionTestLists(BOX_ATTACK, 5, BOX_HURT, 4);
    CollisionTestLists(BOX_TOUCH, 4, BOX_BODY, 5);
    CollisionTestLists(BOX_ATTACK, LIST_PLAYER_ATTACK, BOX_TOUCH, 4);
    CollisionTestLists(BOX_ATTACK, LIST_PLAYER_ATTACK, BOX_HURT, 4);
    CollisionTestLists(BOX_ATTACK, LIST_ENEMY_ATTACK, BOX_TOUCH, 4);
    CollisionTestLists(BOX_ATTACK, LIST_ENEMY_ATTACK, BOX_HURT, 4);
    CollisionTestLists(BOX_ATTACK, 5, BOX_TOUCH, 5);
    CollisionTestLists(BOX_ATTACK, 5, BOX_HURT, 5);
    CollisionTestLists(BOX_TOUCH, 5, BOX_BODY, 5);
    CollisionTestLists(BOX_ATTACK, LIST_PLAYER_ATTACK, BOX_TOUCH, 5);
    CollisionTestLists(BOX_ATTACK, LIST_PLAYER_ATTACK, BOX_HURT, 5);
    CollisionTestLists(BOX_ATTACK, LIST_ENEMY_ATTACK, BOX_TOUCH, 5);
    CollisionTestLists(BOX_ATTACK, LIST_ENEMY_ATTACK, BOX_HURT, 5);
    CollisionTestLists(BOX_TOUCH, 12, BOX_BODY, 5);
    CollisionTestLists(BOX_TOUCH, LIST_TOUCH_ALL, BOX_BODY, 5);
    CollisionTestLists(BOX_ATTACK, LIST_PLAYER_ATTACK, BOX_TOUCH, LIST_GRAPPLE);
    CollisionTestLists(BOX_ATTACK, LIST_PLAYER_ATTACK, BOX_HURT, LIST_GRAPPLE);
}

void CollisionTestLists(s32 type, s32 list, s32 otherType, s32 otherList) {
    Entity* ent;
    Entity* other;

    for (ent = g_EntityLists[list]; ent != NULL; ent = ent->next) {
        EntityData* data = ent->data;

        if (!(data->props.flags & PROPS_COLLIDABLE) ||
            (data->flags.half[0] & ENTITY_NEW) ||
            ((data->props.ignoreLists >> otherList) & 1)) {
            continue;
        }
        for (other = g_EntityLists[otherList]; other != NULL;
             other = other->next) {
            EntityData* otherData;

            if (ent == other) {
                continue;
            }
            //! @bug Never true: CollisionPass, the one caller, passes only
            //! BOX_TOUCH, BOX_HURT and BOX_BODY as `otherType`, so the player
            //! and the actor the Rig holds (g_RigHeldActor) are never skipped.
            if (ent == g_PlayerEntity && other == g_RigHeldActor &&
                otherType == BOX_ATTACK) {
                continue;
            }
            otherData = other->data;
            //! @bug Tests `data`'s ENTITY_NEW again instead of `otherData`'s,
            //! so a new entity is still tested as `other`.
            if (!(otherData->props.flags & PROPS_COLLIDABLE) ||
                (data->flags.half[0] & ENTITY_NEW) ||
                ((otherData->props.ignoreLists >> list) & 1)) {
                continue;
            }
            CollisionTestEntityPair(type, ent, otherType, other);
        }
    }
}

// For each pair of boxes that overlap, fires on each entity the event of its
// own box type (EntityFireEvent).
void CollisionTestEntityPair(
    s32 type, Entity* ent, s32 otherType, Entity* other) {
    CollisionBox body;
    CollisionBox otherBody;
    CollisionBox* boxes;
    CollisionBox* otherBoxes;
    CollisionBox* box;
    CollisionBox* otherBox;
    s32 count;
    s32 otherCount;
    s32 i;
    s32 j;
    EntityData* data = ent->data;
    EntityData* otherData = other->data;

    switch (type) {
    case BOX_ATTACK:
    case BOX_TOUCH:
    case BOX_HURT:
        boxes = data->boxLists[type];
        count = data->boxCounts[type];
        break;
    case BOX_BODY:
        // Through `boxes`: stores to `body` itself give different code.
        boxes = &body;
        boxes->type = type;
        boxes->id = 0;
        boxes->unk6 = 0;
        boxes->unk7 = 0;
        boxes->bounds.min[0] = ent->matrix.t[0] - (data->props.width << 11);
        boxes->bounds.max[0] = ent->matrix.t[0] + (data->props.width << 11);
        boxes->bounds.max[1] = ent->matrix.t[1];
        boxes->bounds.min[1] = boxes->bounds.max[1] - FIXED(data->props.height);
        boxes->bounds.min[2] = ent->matrix.t[2] - (data->props.width << 11);
        boxes->bounds.max[2] = ent->matrix.t[2] + (data->props.width << 11);
        count = 1;
        break;
    default:
        return;
    }
    switch (otherType) {
    case BOX_ATTACK:
    case BOX_TOUCH:
    case BOX_HURT:
        otherBoxes = otherData->boxLists[otherType];
        otherCount = otherData->boxCounts[otherType];
        break;
    case BOX_BODY:
        otherBoxes = &otherBody;
        otherBoxes->type = otherType;
        otherBoxes->id = 0;
        otherBoxes->unk6 = 0;
        otherBoxes->unk7 = 0;
        otherBoxes->bounds.min[0] =
            other->matrix.t[0] - (otherData->props.width << 11);
        otherBoxes->bounds.max[0] =
            other->matrix.t[0] + (otherData->props.width << 11);
        otherBoxes->bounds.max[1] = other->matrix.t[1];
        otherBoxes->bounds.min[1] =
            otherBoxes->bounds.max[1] - FIXED(otherData->props.height);
        otherBoxes->bounds.min[2] =
            other->matrix.t[2] - (otherData->props.width << 11);
        otherBoxes->bounds.max[2] =
            other->matrix.t[2] + (otherData->props.width << 11);
        otherCount = 1;
        break;
    default:
        return;
    }
    for (i = 0, box = boxes; i < count; i++, box = box->next) {
        for (j = 0, otherBox = otherBoxes; j < otherCount; j++,
            otherBox = otherBox->next) {
            if (AabbOverlap(&box->bounds, &otherBox->bounds)) {
                data->contactBox = box;
                otherData->contactBox = otherBox;
                data->contact = other;
                otherData->contact = ent;
                EntityFireEvent(data, type);
                EntityFireEvent(otherData, otherType);
            }
        }
    }
}

s32 AabbOverlap(Aabb* a, Aabb* b) {
    if (a->max[0] < b->min[0] || a->min[0] > b->max[0] ||
        a->max[2] < b->min[2] || a->min[2] > b->max[2]) {
        return 0;
    }
    // Apart: in the test above, y would share the `return 0` of x and z.
    if (a->max[1] < b->min[1]) {
        return 0;
    }
    return a->min[1] <= b->max[1];
}
