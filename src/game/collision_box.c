// SPDX-License-Identifier: AGPL-3.0-or-later
// The collision_box module (EntityListsFrameReset to EntityBoxesDraw): see
// collision_box.h.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "gte.h"
#include "lines.h"
#include "world.h"
#include "collision_box.h"
#include "text.h"
#include "actor.h"

// Starts the entities' logic frame. flashAddR to flashSubB are the flash
// colours they add up for ScreenFlashDraw; flags.half[1] keeps last frame's
// flags.
void EntityListsFrameReset(void) {
    s32 i = 0;
    Entity** p = g_EntityLists;

    g_ScriptGlobals.vars.flashAddR = 0;
    g_ScriptGlobals.vars.flashAddG = 0;
    g_ScriptGlobals.vars.flashAddB = 0;
    g_ScriptGlobals.vars.flashSubR = 0;
    g_ScriptGlobals.vars.flashSubG = 0;
    g_ScriptGlobals.vars.flashSubB = 0;

    do {
        Entity* node = *p;

        if (node != NULL) {
            do {
                EntityData* data = node->data;

                data->pauseDraw = NULL;
                data->boxLists[BOX_ATTACK] = NULL;
                data->boxCounts[BOX_ATTACK] = 0;
                data->boxLists[BOX_TOUCH] = NULL;
                data->boxCounts[BOX_TOUCH] = 0;
                data->boxLists[BOX_HURT] = NULL;
                data->boxCounts[BOX_HURT] = 0;
                data->boxLists[4] = NULL;
                data->boxCounts[4] = 0;
                data->flags.half[1] = data->flags.half[0];
                node = node->next;
            } while (node != NULL);
        }

        i++;
        p++;
    } while (i < ENTITY_LIST_COUNT);
}

// Sets `box` from `rec` in world space (20.12). `ent`'s rotation must already
// be in the GTE; the centre is rotated in two parts, its sign and its low 15
// bits.
void CollisionModelBoxTransform(Entity* ent, KxpsBox* rec, CollisionBox* box) {
    VECTOR pos;
    VECTOR extent;
    VECTOR hi;
    VECTOR lo;
    MATRIX* m;
    EntityData* data;

    m = &ent->matrix;
    hi.vx = -(rec->centerX.byte[1] >> 7);
    hi.vy = -(rec->centerY.byte[1] >> 7);
    hi.vz = -(rec->centerZ.byte[1] >> 7);
    gte_ldlvl(&hi);
    gte_rtir_sf0();
    lo.vx = rec->centerX.half & 0x7FFF;
    lo.vy = rec->centerY.half & 0x7FFF;
    lo.vz = rec->centerZ.half & 0x7FFF;
    gte_stlvnl(&hi);
    gte_ldlvl(&lo);
    gte_rtir_sf0();
    hi.vx <<= 15;
    hi.vy <<= 15;
    hi.vz <<= 15;
    gte_stlvnl(&lo);
    hi.vx += lo.vx + m->t[0];
    hi.vy += lo.vy + m->t[1];
    hi.vz += lo.vz + m->t[2];
    pos.vx = hi.vx;
    pos.vy = hi.vy;
    pos.vz = hi.vz;

    data = ent->data;
    extent.vx = (rec->halfX * data->props.axisScale[0]) << 4;
    extent.vy = (rec->halfY * data->props.axisScale[1]) << 4;
    extent.vz = (rec->halfZ * data->props.axisScale[2]) << 4;
    box->bounds.min[0] = pos.vx - extent.vx;
    box->bounds.min[1] = pos.vy - extent.vy;
    box->bounds.min[2] = pos.vz - extent.vz;
    box->bounds.max[0] = pos.vx + extent.vx;
    box->bounds.max[1] = pos.vy + extent.vy;
    box->bounds.max[2] = pos.vz + extent.vz;
    box->type = rec->type;
    box->id = rec->id;
    box->unk6 = rec->unk2;
    box->unk7 = rec->unk3;
}

void CollisionAddModelBoxes(void) {
    s32 list;
    Entity* ent;
    EntityData* data;
    KxpsFrame* frame;
    MATRIX* m;
    KxpsBox* rec;
    CollisionBox* box;
    KxpsPoint* src;
    EntityPoint* point;
    VECTOR pos;
    u32 count;
    s32 i;

    for (list = 0; list < ENTITY_LIST_COUNT; list++) {
        // A while loop: the skip path's own `ent->next` gives ent the weight
        // that puts it in $s5 (a for loop's `continue` does not).
        ent = g_EntityLists[list];
        while (ent != NULL) {
            data = ent->data;
            frame = data->animFrame;
            data->boxCounts[BOX_POINTS] = 0;
            if (frame == NULL || !(frame->head.word & 0xFFFF0000)) {
                ent = ent->next;
                continue;
            }
            m = &ent->matrix;
            gte_SetRotMatrix(m);
            gte_SetTransMatrix(m);
            if (frame->head.byte[2] != 0 &&
                (data->props.flags & PROPS_COLLIDABLE) &&
                data->list != LIST_NO_COLLISION) {
                count = g_CollisionBoxCount + frame->head.byte[2];
                if (count < COLLISION_POOL_SIZE) {
                    rec = frame->boxes;
                    g_CollisionBoxCount = count;
                    box = g_CollisionBoxNext;
                    for (i = 0; i < frame->head.byte[2]; i++) {
                        CollisionModelBoxTransform(ent, rec, box);
                        box->next = data->boxLists[rec->type];
                        data->boxLists[rec->type] = box;
                        data->boxCounts[rec->type]++;
                        rec++;
                        box++;
                    }
                    g_CollisionBoxNext = box;
                } else {
                    TextPrint("ACTOR COLLISION OUT", 20, 30, 0);
                }
            }
            if (data->props.flags & PROPS_POINTS) {
                data->boxCounts[BOX_POINTS] = frame->head.byte[3];
                if (data->boxCounts[BOX_POINTS] != 0) {
                    src = frame->points;
                    point = data->points;
                    for (i = 0; i < data->boxCounts[BOX_POINTS]; i++) {
                        point->id = src->id;
                        pos.vx = src->pos[0];
                        pos.vy = src->pos[1];
                        pos.vz = src->pos[2];
                        gte_ldlvl(&pos);
                        gte_rtir_sf0();
                        gte_stlvnl(&pos);
                        pos.vx += m->t[0];
                        pos.vy += m->t[1];
                        pos.vz += m->t[2];
                        point->pos[0] = pos.vx;
                        point->pos[1] = pos.vy;
                        point->pos[2] = pos.vz;
                        point++;
                        src++;
                    }
                }
            }
            ent = ent->next;
        }
    }
}

// Takes a box from the pool for the record `rec` at `pos` (20.12) and links
// it into the list of its type; NULL without an entity or a free box.
CollisionBox* CollisionBoxAdd(EntityData* data, s32* pos, KxpsBox* rec) {
    CollisionBox* box;

    if (data == NULL) {
        g_ErrorCount++;
        return NULL;
    }
    if (g_CollisionBoxCount >= COLLISION_POOL_SIZE) {
        TextPrint("OUT OF COLLISIONS", 20, 20, 0);
        return NULL;
    }
    g_CollisionBoxCount++;
    data->boxCounts[rec->type]++;
    box = g_CollisionBoxNext;
    g_CollisionBoxNext = box + 1;
    box->next = data->boxLists[rec->type];
    data->boxLists[rec->type] = box;
    box->type = rec->type;
    box->id = rec->id;
    box->unk6 = 0;
    box->unk7 = 0;
    box->bounds.min[0] = pos[0] + FIXED(rec->centerX.half - rec->halfX);
    box->bounds.min[1] = pos[1] + FIXED(rec->centerY.half - rec->halfY);
    box->bounds.min[2] = pos[2] + FIXED(rec->centerZ.half - rec->halfZ);
    box->bounds.max[0] = pos[0] + FIXED(rec->centerX.half + rec->halfX);
    box->bounds.max[1] = pos[1] + FIXED(rec->centerY.half + rec->halfY);
    box->bounds.max[2] = pos[2] + FIXED(rec->centerZ.half + rec->halfZ);
    return box;
}

// Debug overlay: the entity's box lists 1 to 4, a cube around each of its
// points and its body box.
void EntityBoxesDraw(Entity* ent) {
    EntityData* data;
    CollisionBox* box;
    EntityPoint* point;
    VECTOR min;
    VECTOR max;
    s32 i;

    data = ent->data;
    box = data->boxLists[BOX_ATTACK];
    for (i = 0; i < data->boxCounts[BOX_ATTACK]; i++) {
        DrawWorldBox(box->bounds.min, box->bounds.max, 0, box->id);
        box = box->next;
    }
    box = data->boxLists[BOX_TOUCH];
    for (i = 0; i < data->boxCounts[BOX_TOUCH]; i++) {
        DrawWorldBox(box->bounds.min, box->bounds.max, 1, box->id);
        box = box->next;
    }
    box = data->boxLists[BOX_HURT];
    for (i = 0; i < data->boxCounts[BOX_HURT]; i++) {
        DrawWorldBox(box->bounds.min, box->bounds.max, 2, box->id);
        box = box->next;
    }
    box = data->boxLists[4];
    for (i = 0; i < data->boxCounts[4]; i++) {
        DrawWorldBox(box->bounds.min, box->bounds.max, 7, box->id);
        box = box->next;
    }

    point = data->points;
    for (i = 0; i < data->boxCounts[BOX_POINTS]; i++) {
        min.vx = point->pos[0] - 0xC000;
        min.vy = point->pos[1] - 0xC000;
        min.vz = point->pos[2] - 0xC000;
        max.vx = point->pos[0] + 0xC000;
        max.vy = point->pos[1] + 0xC000;
        max.vz = point->pos[2] + 0xC000;
        DrawWorldBox(&min.vx, &max.vx, 4, point->id);
        point++;
    }

    min.vx = ent->matrix.t[0] - (data->props.width << 11);
    max.vx = ent->matrix.t[0] + (data->props.width << 11);
    max.vy = ent->matrix.t[1];
    min.vy = max.vy - FIXED(data->props.height);
    min.vz = ent->matrix.t[2] - (data->props.width << 11);
    max.vz = ent->matrix.t[2] + (data->props.width << 11);
    DrawWorldBox(&min.vx, &max.vx, 4, 0);
}
