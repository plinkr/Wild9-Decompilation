// SPDX-License-Identifier: AGPL-3.0-or-later
// The world module (WorldRenderModel to EntityCopyTransform): drawing the
// world's and the entities' meshes, placing and drawing the entity lists, the
// collision box pool, the entity allocator and the script's entity selector.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "gte.h"
#include "rotate.h"
#include "lines.h"
#include "path.h"
#include "world.h"
#include "heap.h"
#include "collision_box.h"
#include "actor.h"
#include "script.h"

s16 g_DbgPolyCounter;
s16 g_DbgModelsOnScreen;
s16 g_DbgModelsProcessed;
CollisionBox* g_CollisionBoxNext;
Entity* g_PlayerEntity;
u32 g_CollisionBoxCount;
CollisionBox g_CollisionBoxPool[COLLISION_POOL_SIZE];

// Counts the mesh for the debug overlay and builds its polygons downwards from
// `prim` with one of the handwritten builders (DEBUG_WIREFRAME and
// DEBUG_GOURAUD choose the variant).
void* WorldRenderModel(void* prim, MeshNode* model, u8* mrg) {
    g_DbgModelsProcessed++;
    if (g_ScriptGlobals.vars.debugFlags & DEBUG_MODEL_BOXES) {
        DrawBox(&model->boxMin, &model->boxMax, 7);
    }
    g_DbgPolyCounter += model->faceCount;
    //! @bug Counted before the builders cull the mesh off screen, as
    //! g_DbgModelsProcessed above: MODELS ON SCREEN always equals MODELS
    //! PROCESSED in the debug overlay.
    g_DbgModelsOnScreen++;
    if (model->flags & MESH_DRAWABLE) {
        if (!(g_ScriptGlobals.vars.debugFlags &
              (DEBUG_WIREFRAME | DEBUG_GOURAUD))) {
            return MeshDrawTextured(prim, model, mrg);
        } else if (g_ScriptGlobals.vars.debugFlags & DEBUG_WIREFRAME) {
            return MeshDrawWireframe(prim, model, mrg);
        } else {
            return MeshDrawGouraud(prim, model, mrg);
        }
    }
    return prim;
}

// MatrixCompose with the GTE light matrix, which the caller loaded, in place
// of m0's rotation: out = L * m1, translation L * m1->t + m0->t.
void MatrixComposeLight(MATRIX* m0, MATRIX* m1, MATRIX* out) {
    VECTOR hi;
    VECTOR lo;
    SVECTOR col;

    col.vx = m1->m[0][0];
    col.vy = m1->m[1][0];
    col.vz = m1->m[2][0];
    gte_ldv0(&col);
    gte_llv0();
    col.vx = m1->m[0][1];
    col.vy = m1->m[1][1];
    col.vz = m1->m[2][1];
    gte_stclmv(&out->m[0][0]);
    gte_ldv0(&col);
    gte_llv0();
    col.vx = m1->m[0][2];
    col.vy = m1->m[1][2];
    col.vz = m1->m[2][2];
    gte_stclmv(&out->m[0][1]);
    gte_ldv0(&col);
    gte_llv0();
    hi.vx = m1->t[0] >> 15;
    hi.vy = m1->t[1] >> 15;
    hi.vz = m1->t[2] >> 15;
    gte_stclmv(&out->m[0][2]);
    gte_ldlvl(&hi);
    gte_llir_sf0();
    lo.vx = m1->t[0] & 0x7FFF;
    lo.vy = m1->t[1] & 0x7FFF;
    lo.vz = m1->t[2] & 0x7FFF;
    gte_stlvnl(&hi);
    gte_ldlvl(&lo);
    gte_llir();
    hi.vx <<= 3;
    hi.vy <<= 3;
    hi.vz <<= 3;
    gte_stlvnl(&lo);
    out->t[0] = hi.vx + lo.vx + m0->t[0];
    out->t[1] = hi.vy + lo.vy + m0->t[1];
    out->t[2] = hi.vz + lo.vz + m0->t[2];
}

// out = m0 * m1, with the translation m0 * m1->t + m0->t. The translation is
// rotated in two 15 bit halves so that the products do not overflow.
void MatrixCompose(MATRIX* m0, MATRIX* m1, MATRIX* out) {
    VECTOR hi;
    VECTOR lo;
    SVECTOR col;

    gte_SetRotMatrix(m0);
    col.vx = m1->m[0][0];
    col.vy = m1->m[1][0];
    col.vz = m1->m[2][0];
    gte_ldv0(&col);
    gte_rtv0();
    col.vx = m1->m[0][1];
    col.vy = m1->m[1][1];
    col.vz = m1->m[2][1];
    gte_stclmv(&out->m[0][0]);
    gte_ldv0(&col);
    gte_rtv0();
    col.vx = m1->m[0][2];
    col.vy = m1->m[1][2];
    col.vz = m1->m[2][2];
    gte_stclmv(&out->m[0][1]);
    gte_ldv0(&col);
    gte_rtv0();
    hi.vx = m1->t[0] >> 15;
    hi.vy = m1->t[1] >> 15;
    hi.vz = m1->t[2] >> 15;
    gte_stclmv(&out->m[0][2]);
    gte_ldlvl(&hi);
    gte_rtir_sf0();
    lo.vx = m1->t[0] & 0x7FFF;
    lo.vy = m1->t[1] & 0x7FFF;
    lo.vz = m1->t[2] & 0x7FFF;
    gte_stlvnl(&hi);
    gte_ldlvl(&lo);
    gte_rtir();
    hi.vx <<= 3;
    hi.vy <<= 3;
    hi.vz <<= 3;
    gte_stlvnl(&lo);
    out->t[0] = hi.vx + lo.vx + m0->t[0];
    out->t[1] = hi.vy + lo.vy + m0->t[1];
    out->t[2] = hi.vz + lo.vz + m0->t[2];
}

// A part without PART_NOT_DRAWN has a mesh as data. The u8 return's truncation
// keeps the drawing loop long enough that the mask stays in it.
static inline u8 PartDrawsMesh(Entity* ent) {
    return ent->flagsKind.half[1] == ENTITY_KIND_PART &&
           !(ent->flagsKind.half[0] & PART_NOT_DRAWN);
}

// Draws the meshes of a part list, each with `view` times the part's matrix,
// into one primitive buffer of 0x34 bytes per face; with no buffer the
// entity is not drawn.
void EntityPartsDraw(Entity* list, MATRIX* view) {
    MATRIX m;
    Entity* ent;
    MeshNode* mesh;
    s32 size;
    u8* buf;
    void* prim;

    size = 0;
    for (ent = list; ent != NULL; ent = ent->next) {
        if (PartDrawsMesh(ent)) {
            mesh = ent->data;
            if (mesh != NULL) {
                size += mesh->faceCount;
            }
        }
    }
    size *= 0x34;
    buf = HeapAllocTop(size);
    if (buf != NULL) {
        prim = buf + size;
        ent = list;
        while (ent != NULL) {
            if (!PartDrawsMesh(ent)) {
                ent = ent->next;
                continue;
            }
            mesh = ent->data;
            if (mesh == NULL) {
                ent = ent->next;
                continue;
            }
            MatrixCompose(view, &ent->matrix, &m);
            gte_SetRotMatrix(&m);
            gte_SetTransMatrix(&m);
            prim = WorldRenderModel(prim, mesh, mesh->mrg);
            ent = ent->next;
        }
        if (prim == buf + size) {
            HeapFree(buf);
        } else {
            prim = HeapShrinkFront(buf, prim);
            HeapFreeDeferred(prim);
        }
    }
}

// Draws the entities of a list until one that is not a SPRITE or a MODEL: a
// SPRITE's particle gets its position and angles, a MODEL composes its matrix
// with the camera's `m`, projects its origin to `screenX`, `screenY` and
// `screenZ`, and draws its parts with that matrix.
void EntityListDraw(Entity* ent, MATRIX* m) {
    VECTOR pos;
    MATRIX mat;
    SVECTOR origin;
    EntityData* obj;
    Sprite* sprite;
    u8 flags;

    for (; ent != NULL; ent = ent->next) {
        ScriptGlobalVars* base = &g_ScriptGlobals.vars;
        EntityData* data = ent->data;

        switch (ent->flagsKind.half[1]) {
        case ENTITY_KIND_SPRITE:
            if (ent->sprite != NULL) {
                if (!(ent->sprite->sprite->flags & SPRITE_SCREEN)) {
                    ent->sprite->x = ent->matrix.t[0];
                    ent->sprite->y = ent->matrix.t[1];
                    ent->sprite->z = ent->matrix.t[2];
                }
                if (ent->sprite->sprite->flags & SPRITE_ENTITY_ANGLES) {
                    ent->sprite->rotX = data->props.rot[0].angle;
                    ent->sprite->rotY = data->props.rot[1].angle +
                                        data->pathState.angle + 0x400;
                    ent->sprite->rotZ = data->props.rot[2].angle;
                }
                if (ent->sprite->sprite->flags & SPRITE_ENTITY_SCALE) {
                    ent->sprite->sprite->scale = data->props.scale;
                }
                if (data->props.facing == 1) {
                    sprite = ent->sprite->sprite;
                    flags = sprite->flags & ~SPRITE_FLIP_X;
                } else {
                    sprite = ent->sprite->sprite;
                    flags = sprite->flags | SPRITE_FLIP_X;
                }
                sprite->flags = flags;
            }
            break;
        case ENTITY_KIND_MODEL:
            pos.vx = ent->matrix.t[0];
            pos.vy = ent->matrix.t[1];
            pos.vz = ent->matrix.t[2];
            g_DbgActorsProcessed++;
            ent->matrix.t[0] >>= 12;
            ent->matrix.t[1] >>= 12;
            ent->matrix.t[2] >>= 12;
            MatrixComposeLight(m, &ent->matrix, &mat);
            ent->matrix.t[0] = pos.vx;
            ent->matrix.t[1] = pos.vy;
            ent->matrix.t[2] = pos.vz;
            obj = ent->data;
            gte_SetRotMatrix(&mat);
            gte_SetTransVector(mat.t);
            origin.vx = 0;
            origin.vy = 0;
            origin.vz = 0;
            gte_ldv0(&origin);
            gte_rtps();
            gte_stsxy(&obj->screenX);
            gte_stlvnl2(&obj->screenZ);
            if (ent->flagsKind.half[0] & ACTOR_AT_CAMERA) {
                mat.t[0] = 0;
                mat.t[1] = 0;
                mat.t[2] = 0;
            }
            break;
        default:
            return;
        }
        if (base->debugFlags & DEBUG_ENTITY_BOXES) {
            EntityBoxesDraw(ent);
        }
        if (ent->parts != NULL && ent->flagsKind.half[1] == ENTITY_KIND_MODEL &&
            !(data->flags.half[0] & ENTITY_HIDDEN)) {
            EntityPartsDraw(ent->parts, &mat);
        }
    }
}

// Frees the entities flagged for removal, places the others and draws each
// list with the camera matrix.
void EntityListsDraw(void) {
    MATRIX m = *g_CameraMatrix;
    s32 i;

    for (i = 0; i < ENTITY_LIST_COUNT; i++) {
        Entity* node = g_EntityLists[i];

        if (node != NULL) {
            do {
                EntityData* data = node->data;
                Entity* next = node->next;

                if ((data->flags.word & (ENTITY_HAS_SPAWN_POINT |
                                         ENTITY_REMOVE)) == ENTITY_REMOVE) {
                    ActorUnlinkAndFree(node);
                } else {
                    EntityUpdateTransform(node);
                }
                node = next;
            } while (node != NULL);
            EntityListDraw(g_EntityLists[i], &m);
        }
    }
}

// Places the entity: position from its path state plus the motion offsets
// (EntitySetPathPosition's three stores; that inline function is path.c's)
// and, with PROPS_BUILD_MATRIX, its matrix: the scale `axisScale` rotated about
// z, y and x by the angles `rot`, then about y again by the path angle
// (PROPS_PATH_YAW).
void EntityUpdateTransform(Entity* ent) {
    MATRIX m;
    EntityData* data = ent->data;
    s32 flags = data->props.flags;
    s16 x;
    s16 y;
    s16 z;
    s16 y2 = 0;

    if (flags & PROPS_ON_PATH) {
        x = data->props.rot[0].angle;
        y = data->props.rot[1].angle + data->props.facingAngle;
        z = data->props.rot[2].angle;
        if (flags & PROPS_PATH_YAW) {
            y2 = data->pathState.angle;
        }
        if (flags & PROPS_SLOPE_PITCH) {
            x += data->props.slope;
        }
    } else {
        x = data->props.rot[0].angle;
        y = data->props.rot[1].angle;
        z = data->props.rot[2].angle;
    }
    ent->matrix.t[0] = data->pathState.x + data->props.velocity[0].oscApplied;
    ent->matrix.t[1] = data->pathState.y + data->props.velocity[1].oscApplied;
    ent->matrix.t[2] = data->pathState.z + data->props.velocity[2].oscApplied;
    if (data->props.flags & PROPS_BUILD_MATRIX) {
        m.m[0][0] = data->props.axisScale[0] << 4;
        m.m[0][1] = 0;
        m.m[0][2] = 0;
        m.m[1][0] = 0;
        m.m[1][1] = data->props.axisScale[1] << 4;
        m.m[1][2] = 0;
        m.m[2][0] = 0;
        m.m[2][1] = 0;
        m.m[2][2] = data->props.axisScale[2] << 4;
        ROT_Z(m, z);
        ROT_Y(m, y);
        ROT_X(m, x);
        ROT_Y(m, y2);
        ent->matrix.m[0][0] = m.m[0][0];
        ent->matrix.m[0][1] = m.m[0][1];
        ent->matrix.m[0][2] = m.m[0][2];
        ent->matrix.m[1][0] = m.m[1][0];
        ent->matrix.m[1][1] = m.m[1][1];
        ent->matrix.m[1][2] = m.m[1][2];
        ent->matrix.m[2][0] = m.m[2][0];
        ent->matrix.m[2][1] = m.m[2][1];
        ent->matrix.m[2][2] = m.m[2][2];
    }
}

void CollisionPoolReset(void) {
    g_CollisionBoxCount = 0;
    g_CollisionBoxNext = g_CollisionBoxPool;
}

void EntityInit(Entity* ent) {
    ent->prev = NULL;
    ent->next = NULL;
    ent->parts = NULL;
    ent->flagsKind.half[0] = 0;
    ent->flagsKind.half[1] = ENTITY_KIND_NONE;
    ent->data = NULL;
    ent->sprite = NULL;
    ent->scaleXY.half[0] = 0x1000;
    ent->scaleXY.half[1] = 0x1000;
    ent->scaleZ = 0x1000;
    ent->rotX = 0;
    ent->unk40 = 0;
    ent->unk42 = 0;
    ent->velX = 0;
    ent->velY = 0;
    ent->velZ = 0;
}

Entity* EntityAlloc(void) {
    Entity* node = HeapAlloc(sizeof(Entity));

    if (node != NULL) {
        EntityInit(node);
    }

    return node;
}

// The entity a script's selector byte names, relative to `ent`; NULL for a
// target whose data no longer carries the generation the target recorded.
Entity* ScriptSelectEntity(Entity* ent, s32 which) {
    EntityData* data = ent->data;
    EntityData* targetData;

    switch (which) {
    case SELECT_SELF:
        break;
    case SELECT_TARGET:
        ent = data->target.entity;
        if (ent != NULL) {
            targetData = ent->data;
            if (targetData->generation != data->target.generation) {
                ent = NULL;
            }
        }
        break;
    case SELECT_CONTACT:
        ent = data->contact;
        break;
    case SELECT_PARENT:
        ent = data->parent;
        break;
    case SELECT_HELD:
        ent = data->held;
        break;
    case SELECT_SPAWNED:
        ent = g_SpawnedActor;
        break;
    case SELECT_PLAYER:
        ent = g_PlayerEntity;
        break;
    default:
        ent = NULL;
        break;
    }
    return ent;
}

// Puts `dst` where `src` is on its path (TRANSFORM_KEEP_HEIGHT keeps `dst`'s
// height).
void EntityCopyTransform(Entity* src, Entity* dst, s32 flags) {
    EntityData* srcData = src->data;
    EntityData* dstData = dst->data;
    PathState* srcState = &srcData->pathState;
    PathState* dstState = &dstData->pathState;
    s32 saved;

    if ((srcData->props.flags & PROPS_ON_PATH) &&
        (dstData->props.flags & PROPS_ON_PATH)) {
        if (flags & TRANSFORM_KEEP_HEIGHT) {
            saved = dstState->y;
            PathStateCopy(srcState, dstState);
            dstState->y = saved;
        } else {
            PathStateCopy(srcState, dstState);
            dst->matrix.t[1] = src->matrix.t[1];
        }
        dst->matrix.t[0] = src->matrix.t[0];
        dst->matrix.t[2] = src->matrix.t[2];
        dstData->props.facing = srcData->props.facing;
        dstData->props.facingAngle = srcData->props.facingAngle;
        dstData->props.facingTarget = srcData->props.facingTarget;
    }
}
