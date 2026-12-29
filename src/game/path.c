// SPDX-License-Identifier: AGPL-3.0-or-later
// The path module (PathTakeLink to EntitySetPathPosition): entities that
// follow the level's paths, the camera keys of each path point and the world
// models they show, and an entity's distance to its target.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "gte.h"
#include "lines.h"
#include "physics.h"
#include "path.h"
#include "world.h"
#include "heap.h"
#include "actor.h"
#include "script_native.h"

s32 g_PathCount;
u8* g_InstanceColors;
PathHeader* g_Paths;

s32 PathTakeLink(
    PathState* state, PathHeader* path, PathPoint* point, s32 dir) {
    PathLink* link;
    PathHeader* target;
    PathPoint* dest;

    if (point->link < 0xFF) {
        link = &path->links[point->link];
        if (!(link->flags & PATH_LINK_DISABLED) &&
            ((link->flags & PATH_LINK_FORWARD) ? dir > 0 : dir < 0)) {
            target = &state->paths[link->path];
            dest = &target->points[link->point];
            if (FIXED(dest->y + (state->height >> 2)) >= state->y) {
                state->pathIndex = link->path;
                state->path = target;
                state->point = link->point;
                state->step = 0;
                return 1;
            }
        }
    }
    return 0;
}

s32 PathStep(PathState* state, PathHeader* path, s32 count, s32* moved) {
    PathPoint* point;
    s32 step;
    s32 used;

    point = &path->points[state->point];
    step = state->step + count;

    if (step < 0) {
        used = -state->step;
        if (PathTakeLink(state, path, point, count)) {
            *moved = 1;
        } else if (state->point == 0) {
            state->step = 0;
            state->flags.half[0] |= PATH_STATE_AT_START;
            *moved = 0;
        } else {
            state->point--;
            if (point[-1].steps != 0) {
                used--;
                state->step = point[-1].steps - 1;
            } else {
                state->step = 0;
            }
            *moved = 1;
        }
    } else if (step >= point->steps) {
        used = point->steps - state->step;
        point = &path->points[++state->point];
        state->step = 0;
        *moved = 1;
        if (!PathTakeLink(state, path, point, count) &&
            state->point >= path->pointCount - 1) {
            state->flags.half[0] |= PATH_STATE_AT_END;
            state->point = path->pointCount - 2;
            point = &path->points[state->point];
            state->step = point->steps;
            *moved = 0;
        }
    } else {
        used = count;
        state->step = step;
        *moved = 0;
    }
    return used;
}

// The same step as PathStep: PathMove picks it while the entity is off the
// path's ground.
s32 PathStepInAir(PathState* state, PathHeader* path, s32 count, s32* moved) {
    return PathStep(state, path, count, moved);
}

void PathMove(PathState* state, s32 dist, s32 margin) {
    PathState copy;
    s32 (*step)(PathState*, PathHeader*, s32, s32*);
    s32 moved;
    s32 done;
    s32 rest;

    if (state != NULL) {
        if (IS_BAD_PTR(state)) {
            g_ErrorCount += 1;
            return;
        }
        rest = dist >> 12;
        if (state->path != NULL) {
            // Reusing the parameter for the speed in steps keeps it in $s3
            // from the entry, as the ROM does.
            dist = rest;
            if (state->y == state->groundY) {
                step = PathStep;
            } else {
                step = PathStepInAir;
            }
            do {
                do {
                    done = step(state, state->path, rest, &moved);
                    rest -= done;
                } while (done != 0);
            } while (moved);
            // A copy moved half the margin toward the nearer end (the start
            // while within the margin of it) tells how far short of it the
            // path stops; the state backs off by that, |speed| + 30 at most.
            if (margin != 0) {
                copy = *state;
                rest = margin >> 1;
                if (FIXED(margin) >= state->distance) {
                    rest = -rest;
                }
                do {
                    do {
                        done = step(&copy, copy.path, rest, &moved);
                        rest -= done;
                    } while (done != 0);
                } while (moved);
                if (FIXED(margin) >= state->distance) {
                    rest = -rest;
                }
                if (rest > 0) {
                    if (dist < 0) {
                        dist = -dist;
                    }
                    if (FIXED(margin) >= state->distance) {
                        if (dist + 30 < rest) {
                            rest = dist + 30;
                        }
                    } else if (dist + 30 < rest) {
                        rest = -dist - 30;
                    } else {
                        rest = -rest;
                    }
                    state->flags.half[0] |= copy.flags.half[0];
                    do {
                        do {
                            done = step(state, state->path, rest, &moved);
                            rest -= done;
                        } while (done != 0);
                    } while (moved);
                }
            }
            PathPointEval(state);
        }
    }
}

void EntityMoveOnPath(Entity* ent, EntityData* data) {
    s32 dx;
    s32 dy;
    s32 dz;
    s32 sinCos;
    s32 sine;
    s32 cosine;
    s32 flags;
    s32 gravity;
    s32 diff;
    s32 minY;

    dx = data->props.velocity[0].motion;
    dy = data->props.velocity[1].motion;
    dz = data->props.velocity[2].motion;
    data->pathState.y += dy;
    PathMove(&data->pathState, dx, data->props.width);
    data->props.velocity[2].oscOffset += dz;
    sinCos = g_SinCosTable[(data->pathState.angle + 0x400) & 0xFFF];
    data->props.velocity[1].oscApplied = data->props.velocity[1].oscOffset;
    sine = sinCos >> 16;
    cosine = (s16)sinCos;
    if (data->props.velocity[0].oscOffset != 0 ||
        data->props.velocity[2].oscOffset != 0) {
        data->props.velocity[0].oscApplied =
            cosine * (data->props.velocity[0].oscOffset >> 12) +
            sine * (data->props.velocity[2].oscOffset >> 12);
        data->props.velocity[2].oscApplied =
            -sine * (data->props.velocity[0].oscOffset >> 12) +
            cosine * (data->props.velocity[2].oscOffset >> 12);
    } else {
        data->props.velocity[0].oscApplied = data->props.velocity[0].oscOffset;
        data->props.velocity[2].oscApplied = data->props.velocity[2].oscOffset;
    }
    if (dy > 0) {
        data->props.fallDistance += dy;
    } else {
        data->props.fallDistance = 0;
    }
    if (data->props.flags & PROPS_ON_SOLID) {
        data->props.fallDistance = 0;
    }
    flags = data->props.flags;
    data->props.flags = flags & ~(PROPS_CEILING | PROPS_ON_SOLID);
    diff = data->pathState.groundY - data->pathState.y;
    gravity = (data->props.gravityScale * g_Gravity) >> 8;
    if (data->pathState.surface == SURFACE_DEATH_FALL) {
        if (diff > 0x100000) {
            data->props.flags &= ~(PROPS_LANDED | PROPS_ON_GROUND);
        } else if (!(data->props.flags & PROPS_ON_GROUND)) {
            data->props.flags |= PROPS_LANDED | PROPS_ON_GROUND;
        } else {
            data->props.flags =
                (data->props.flags | PROPS_ON_GROUND) & ~PROPS_LANDED;
        }
    } else if (!(flags & PROPS_HITS_GROUND) || diff > 0x100000) {
        data->props.flags &= ~(PROPS_LANDED | PROPS_ON_GROUND);
    } else if (diff > 0) {
        if (data->props.flags & PROPS_ON_GROUND) {
            data->props.flags &= ~PROPS_LANDED;
            data->props.fallDistance = 0;
        }
    } else {
        if (!(data->props.flags & PROPS_ON_GROUND)) {
            data->props.flags |= PROPS_LANDED | PROPS_ON_GROUND;
        } else {
            data->props.flags &= ~PROPS_LANDED;
            data->props.fallDistance = 0;
        }
        data->pathState.y = data->pathState.groundY;
        if (dy > 0 && ent != g_RigHeldActor) {
            if ((data->props.flags & PROPS_LANDED) && data->props.bounce != 0) {
                dy = FixedMulShift(dy, data->props.bounce, 8);
                if (-gravity * 2 < dy) {
                    dy = 0;
                }
                data->props.velocity[1].speed = dy;
            } else {
                data->props.velocity[1].speed = gravity;
            }
        }
    }
    if (data->pathState.flags.half[0] &
        (PATH_STATE_AT_END | PATH_STATE_AT_START)) {
        data->props.velocity[0].speed = 0;
    }
    minY = data->pathState.ceilingY + FIXED(data->props.height) -
           data->props.velocity[1].oscApplied;
    if (data->pathState.y < minY &&
        !(data->pathState.flags.half[0] & PATH_STATE_NO_CEILING)) {
        data->pathState.y = minY;
        data->props.flags |= PROPS_CEILING;
        if (data->props.velocity[1].speed < 0) {
            data->props.velocity[1].speed = 0;
        }
    }
}

inline void EntitySetPathPosition(Entity* ent, EntityData* data) {
    ent->matrix.t[0] = data->pathState.x + data->props.velocity[0].oscApplied;
    ent->matrix.t[1] = data->pathState.y + data->props.velocity[1].oscApplied;
    ent->matrix.t[2] = data->pathState.z + data->props.velocity[2].oscApplied;
}

void EntityApplyMotion(Entity* ent) {
    EntityData* data = ent->data;
    Entity* target;

    if (data->props.flags & PROPS_ON_PATH) {
        if ((data->props.flags & PROPS_FOLLOW_TARGET) &&
            (target = ScriptSelectEntity(ent, SELECT_TARGET)) != NULL) {
            EntityCopyTransform(target, ent, 0);
        } else {
            EntityMoveOnPath(ent, data);
        }
    }
    EntitySetPathPosition(ent, data);
    data->props.velocity[0].speedAdd = 0;
    data->props.velocity[1].speedAdd = 0;
    data->props.velocity[2].speedAdd = 0;
    data->props.velocity[0].moveAdd = 0;
    data->props.velocity[1].moveAdd = 0;
    data->props.velocity[2].moveAdd = 0;
    data->props.flags &=
        ~(PROPS_CONTACTS | PROPS_HIT_FROM_ABOVE | PROPS_RIG_CONTACT |
          PROPS_RIG_IMPACT | PROPS_PLAYER_ON_TOP);
}

void EntityListsApplyMotion(void) {
    s32 i = 0;
    Entity** p = g_EntityLists;

    do {
        Entity* node = *p;

        if (node != NULL) {
            do {
                EntityApplyMotion(node);
                node = node->next;
            } while (node != NULL);
        }

        i++;
        p++;
    } while (i < ENTITY_LIST_COUNT);
}

// Sets the state's position, distance, angles and ceiling from its point and
// the next one, interpolated at its step (out of the point's `steps`).
void PathPointEval(PathState* state) {
    PathPoint* point = &state->path->points[state->point];
    PathPoint* next;
    VECTOR v;
    s32 i;

    if (point->steps == 0) {
        state->distance = FIXED(point->distance);
        state->pathX = point->x;
        state->groundY = point->y;
        state->pathZ = point->z;
        state->angle = point->angle;
        if (!(state->flags.half[0] & PATH_STATE_KEEP_SLOPE)) {
            state->slope = point->slope;
        }
        state->ceilingY = FIXED(state->groundY - point->ceilingHeight);
    } else {
        next = point + 1;
        state->distance = FIXED(
            (next->distance - point->distance) * state->step / point->steps +
            point->distance);
        gte_lddp(FIXED(state->step) / point->steps);
        v.vx = next->x - point->x;
        v.vy = next->y - point->y;
        v.vz = next->z - point->z;
        gte_ldlvl(&v);
        gte_gpf12();
        gte_stlvnl(&v);
        state->pathX = point->x + v.vx;
        state->groundY = point->y + v.vy;
        state->pathZ = point->z + v.vz;
        v.vx = (next->angle - point->angle) & 0xFFF;
        if (v.vx > 0x800) {
            v.vx -= 0x1000;
        }
        v.vy = (next->slope - point->slope) & 0xFFF;
        if (v.vy > 0x800) {
            v.vy -= 0x1000;
        }
        v.vz = next->ceilingHeight - point->ceilingHeight;
        gte_ldlvl(&v);
        gte_gpf12();
        gte_stlvnl(&v);
        state->angle = point->angle + v.vx;
        if (!(state->flags.half[0] & PATH_STATE_KEEP_SLOPE)) {
            state->slope = point->slope + v.vy;
        }
        state->ceilingY = FIXED(state->groundY - (point->ceilingHeight + v.vz));
    }
    state->surface = point->surface;
    for (i = 0; i < 2; i++) {
        state->pathFlags[i] = point->flags[i];
    }
    state->pathX <<= 12;
    state->groundY <<= 12;
    state->pathZ <<= 12;
    state->x = state->pathX;
    state->z = state->pathZ;
}

void PathPlace(PathState* state, s16 pathIndex, s16 point, s16 step) {
    PathHeader* path;
    PathPoint* last;

    if (state->paths != NULL) {
        state->pathIndex = pathIndex;
        path = &state->paths[pathIndex];
        state->path = path;
        if (point > path->pointCount - 1) {
            point = path->pointCount - 1;
            //! @bug The step comes from the point index the state had before
            //! (possibly on another path), not from `point`.
            last = &path->points[state->point];
            step = last->steps - 1;
        }
        state->point = point;
        state->step = step;
        PathPointEval(state);
        state->y = state->groundY;
    }
}

void PathsClear(void) { g_Paths = NULL; }

void PathStateInit(PathState* state, PathHeader* paths) {
    PathPoint* point;

    if (paths != NULL) {
        state->pathIndex = 0;
        state->flags.half[0] = 0;
        state->paths = paths;
        state->path = &paths[state->pathIndex];
        state->point = 0;
        state->step = 0;
        state->width = 500;
        state->height = 500;
        state->angle = 0;
        point = &state->path->points[state->point];
        state->pathX = state->x = FIXED(point->x);
        state->groundY = state->y = FIXED(point->y);
        state->pathZ = state->z = FIXED(point->z);
    } else {
        state->paths = NULL;
        state->path = NULL;
    }
}

void PathStateCopy(PathState* src, PathState* dst) {
    if (IS_BAD_PTR(src)) {
        g_ErrorCount += 1;
        return;
    }
    if (IS_BAD_PTR(dst)) {
        g_ErrorCount += 1;
        return;
    }
    dst->paths = src->paths;
    dst->path = src->path;
    dst->flags.half[0] = 0;
    dst->flags.half[1] = 0;
    dst->pathIndex = src->pathIndex;
    dst->point = src->point;
    dst->step = src->step;
    dst->pathX = src->pathX;
    dst->groundY = src->groundY;
    dst->pathZ = src->pathZ;
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->ceilingY = src->ceilingY;
    dst->distance = src->distance;
    dst->angle = src->angle;
    dst->slope = src->slope;
    dst->surface = src->surface;
    dst->pathFlags[0] = src->pathFlags[0];
    dst->pathFlags[1] = src->pathFlags[1];
}

s32 PathStateMeasure(PathState* from, PathState* to, EntityTarget* out) {
    PathPoint* point;
    s32 dx;
    s32 dz;
    s32 sinCos;

    if (from->pathIndex == to->pathIndex) {
        dx = to->distance - from->distance;
        if (dx < 0) {
            out->distance = -dx;
            out->side = -1;
        } else {
            out->distance = dx;
            out->side = 1;
        }
        out->heightDiff = to->y - from->y;
    } else {
        dx = to->x - from->x;
        dz = to->z - from->z;
        out->distance = ApproxDist2d(dx, dz);
        point = &from->path->points[from->point];
        sinCos = g_SinCosTable[point->angle & 0xFFF];
        if (-(sinCos >> 16) * (dx >> 12) + -(s16)sinCos * (dz >> 12) < 0) {
            out->side = -1;
        } else {
            out->side = 1;
        }
        out->heightDiff = to->y - from->y;
    }
    return out->distance;
}

void EntityListsTargetTick(void) {
    s32 i = 0;
    Entity** p = g_EntityLists;

    do {
        Entity* node = *p;

        if (node != NULL) {
            do {
                EntityData* data = node->data;

                if (!(data->flags.half[0] & ENTITY_NEW) &&
                    data->target.entity != NULL) {
                    EntityTarget* target = &data->target;
                    EntityData* other = target->entity->data;

                    if (other->generation != target->generation) {
                        target->entity = NULL;
                    } else if (--data->props.targetTimer <= 0) {
                        data->props.targetTimer = data->props.targetPeriod;
                        PathStateMeasure(
                            &data->pathState, &other->pathState, target);
                    }
                }
                node = node->next;
            } while (node != NULL);
        }

        i++;
        p++;
    } while (i < ENTITY_LIST_COUNT);
}

void EntityTargetUpdateNow(EntityData* data) {
    if (IS_BAD_PTR(data)) {
        g_ErrorCount += 1;
        return;
    }
    data->props.targetTimer = 0;
    EntityTargetUpdate(data);
}

void EntityTargetUpdate(EntityData* data) {
    EntityData* other;

    if (IS_BAD_PTR(data)) {
        g_ErrorCount += 1;
        return;
    }
    if (data->target.entity == NULL) {
        return;
    }
    if (data->props.targetTimer == data->props.targetPeriod) {
        return;
    }
    data->props.targetTimer = data->props.targetPeriod;
    other = data->target.entity->data;
    if (other == NULL) {
        return;
    }
    if (other->generation != data->target.generation) {
        data->target.entity = NULL;
        return;
    }
    if (IS_BAD_PTR(other)) {
        g_ErrorCount += 1;
        return;
    }
    PathStateMeasure(&data->pathState, &other->pathState, &data->target);
}

s32 func_80018F0C(PathState* state, s32* pos) {
    s32 vec[2][3];
    s32 dot;
    s32 dist;

    vec[0][0] = pos[0] - (state->x >> 12);
    vec[0][2] = pos[2] - (state->z >> 12);
    vec[1][0] = -(g_SinCosTable[state->angle & 0xFFF] >> 16);
    vec[1][2] = -(s16)g_SinCosTable[state->angle & 0xFFF];
    dot = vec[0][0] * vec[1][0] + vec[0][2] * vec[1][2];
    dist = ApproxDist2d(vec[0][0], vec[0][2]);
    if (dot < 0) {
        dist = -dist;
    }
    return dist;
}

// Path distance to the nearest link that drops more than an eighth of the
// height: back (PATH_DROP_BACK), forward (PATH_DROP_FORWARD) or the nearer.
// With PATH_DROP_END the end of the path counts as one.
s32 PathDropDistance(PathState* state, u8 flags) {
    PathHeader* path = state->path;
    PathPoint* point;
    s32 best;
    s32 dist;
    s32 i;

    if (path == NULL) {
        return 0x7FFFFFFF;
    }
    best = 0x7FFFFFFF;
    if (flags & PATH_DROP_BACK) {
        i = state->point;
        point = &path->points[i];
        for (; i >= 0; point--, i--) {
            if (point->link < 0xFF) {
                PathLink* link = &path->links[point->link];

                if (link->flags & PATH_LINK_DOWN) {
                    PathPoint* other =
                        &state->paths[link->path].points[link->point];

                    dist = other->y - point->y;
                    dist = ABS(dist);
                    if ((state->height >> 3) < dist) {
                        break;
                    }
                }
            }
        }
        if ((flags & PATH_DROP_END) && i == -1) {
            point++;
            i = 0;
        }
        if (i >= 0) {
            best = state->distance - FIXED(point->distance);
            if (best < 0) {
                best = -best;
            }
        }
    }
    if (flags & PATH_DROP_FORWARD) {
        i = state->point + 1;
        point = &path->points[i];
        for (; i < path->pointCount; point++, i++) {
            if (point->link < 0xFF) {
                PathLink* link = &path->links[point->link];

                if (link->flags & PATH_LINK_DOWN) {
                    PathPoint* other =
                        &state->paths[link->path].points[link->point];

                    dist = other->y - point->y;
                    dist = ABS(dist);
                    if ((state->height >> 3) < dist) {
                        break;
                    }
                }
            }
        }
        if ((flags & PATH_DROP_END) && i == path->pointCount) {
            point--;
            i--;
        }
        if (i < path->pointCount) {
            dist = state->distance - FIXED(point->distance);
            if (dist < 0) {
                dist = -dist;
            }
            if (dist < best) {
                best = dist;
            }
        }
    }
    return best;
}

s32 PathEndPointDistance(PathState* state, s32 index) {
    PathHeader* path = state->path;
    PathPoint* point = &path->points[index];
    s32 diff;

    if (point->link < 0xFF &&
        (path->links[point->link].flags & PATH_LINK_DOWN)) {
        return 0x7FFFFFFF;
    }
    diff = state->distance - FIXED(point->distance);
    if (diff < 0) {
        diff = -diff;
    }
    return diff;
}

s32 PathEndDistance(PathState* state, s8 mode) {
    PathHeader* path = state->path;
    s32 result;
    s32 last;

    if (path == NULL) {
        return 0x7FFFFFFF;
    }
    result = 0x7FFFFFF;
    switch (mode) {
    case PATH_END_FIRST:
        result = PathEndPointDistance(state, 0);
        break;
    case PATH_END_LAST:
        result = PathEndPointDistance(state, path->pointCount - 1);
        break;
    case PATH_END_NEAREST:
        result = PathEndPointDistance(state, 0);
        last = PathEndPointDistance(state, path->pointCount - 1);
        if (last < result) {
            result = last;
        }
        break;
    }
    return result;
}

// Finds within the entity's width a link up to a point level with its top, back
// first and then forward.
s32 PathFindLedge(EntityData* data, PathLedge* out) {
    PathState copy;
    PathState* state;
    PathHeader* path;
    PathPoint* point;
    PathHeader* target;
    PathPoint* dest;
    PathLink* link;
    s32 index;
    s32 dist;
    s32 best;
    s32 result;
    s32 y;
    s32 low;
    s32 high;
    s32 diff;

    state = &data->pathState;
    path = state->path;
    if (path == NULL) {
        return 0;
    }
    best = data->props.width;
    index = state->point;
    point = &path->points[index];
    y = (state->y >> 12) - state->height;
    dist = (state->distance >> 12) - point->distance;
    low = y - (state->height >> 1);
    high = y + (state->height >> 1);
    result = 0;
    while (dist <= best) {
        if (point->link < 0xFF) {
            link = &path->links[point->link];
            target = &state->paths[link->path];
            dest = &target->points[link->point];
            diff = dest->y - point->y;
            if (diff < 0) {
                diff = -diff;
            }
            // The parentheses keep GCC from folding the two flag tests into
            // one mask test, which the ROM does not have.
            if (state->height < diff &&
                !(link->flags & (PATH_LINK_DISABLED | PATH_LINK_FORWARD)) &&
                (!(link->flags & PATH_LINK_DOWN) && dest->y >= low &&
                 dest->y <= high)) {
                result = 1;
                best = dist;
                PathStateCopy(state, &copy);
                copy.point = index;
                copy.step = 0;
                PathMove(&copy, data->props.width << 11, data->props.width);
                out->pathIndex = copy.pathIndex;
                out->point = copy.point;
                out->step = copy.step;
                out->y = FIXED(dest->y);
                out->side = -1;
                break;
            }
        }
        if (--index < 0) {
            break;
        }
        point--;
        dist += point->steps;
    }
    if (state->point >= path->pointCount - 1) {
        return result;
    }
    index = state->point + 1;
    point = &path->points[index];
    dist = point->distance - (state->distance >> 12);
    while (dist <= best) {
        if (point->link < 0xFF) {
            link = &path->links[point->link];
            target = &state->paths[link->path];
            dest = &target->points[link->point];
            diff = dest->y - point->y;
            if (diff < 0) {
                diff = -diff;
            }
            if (state->height < diff && !(link->flags & PATH_LINK_DISABLED) &&
                (link->flags & PATH_LINK_FORWARD) &&
                !(link->flags & PATH_LINK_DOWN) && dest->y >= low &&
                dest->y <= high) {
                result = 1;
                PathStateCopy(state, &copy);
                copy.point = index;
                copy.step = 0;
                PathMove(&copy, -data->props.width << 11, data->props.width);
                out->pathIndex = copy.pathIndex;
                out->point = copy.point;
                out->step = copy.step;
                out->y = FIXED(dest->y);
                out->side = 1;
                break;
            }
        }
        if (++index >= path->pointCount) {
            break;
        }
        dist += point->steps;
        point++;
    }
    return result;
}

void CameraPathUpdate(EntityData* data, CameraPose* pose, s32 mode) {
    PathState* state;
    PathHeader* path;
    CameraKey* key;
    CameraKey* next;
    PathPoint* point;
    PathPoint* nextPoint;
    s32 i;
    s32 groundY;
    s32 steps;
    s32 x0, y0, px, py, z0, pz;
    s32 rx, ry;
    s32 d;
    s32 dist;

    if (data != NULL) {
        state = &data->pathState;
        path = state->path;
        if (path != NULL) {
            // A PATH_FLAG_NO_X_TRACK point sets CAMERA_NO_X_TRACK and clears
            // it again at once; any other point leaves the bit as it was.
            for (i = 0; i < 2; i++) {
                if (state->pathFlags[i] == PATH_FLAG_NO_X_TRACK) {
                    pose->flags |= CAMERA_NO_X_TRACK;
                    break;
                }
            }
            if (i < 2) {
                pose->flags &= ~CAMERA_NO_X_TRACK;
            }
            pose->pathAngle = state->angle;
            key = &path->cameraKeys[state->point];
            point = &path->points[state->point];
            groundY = state->groundY;
            if (point->steps == 0) {
                nextPoint = point;
                next = key;
                steps = 1;
            } else {
                nextPoint = point + 1;
                next = key + 1;
                steps = point->steps;
            }
            d = next->viewX - key->viewX;
            x0 = d * state->step / steps + key->viewX;
            d = next->pivotX + nextPoint->x - key->pivotX - point->x;
            px = d * state->step / steps + key->pivotX + point->x;
            d = next->viewY - key->viewY;
            y0 = d * state->step / steps + key->viewY;
            d = next->pivotY + nextPoint->y - key->pivotY - point->y;
            py = d * state->step / steps + key->pivotY + point->y;
            if (mode & CAMERA_PATH_TRACK_HEIGHT) {
                d = (groundY - data->props.anchor[1]) >> 12;
                py -= d;
            } else {
                dist = groundY - data->props.anchor[1];
                d = dist >> 12;
                if (d >= 2500) {
                    if (d >= 5000) {
                        if (mode & CAMERA_PATH_TRACK_HIGH) {
                            py -= d;
                        } else {
                            py -= dist >> 13;
                        }
                    } else {
                        // `dist` is reused: one value dying twice, in $v1.
                        dist = d - 2500;
                        d = dist * 2;
                        py -= d;
                    }
                }
            }
            d = next->viewZ - key->viewZ;
            z0 = d * state->step / steps + key->viewZ;
            d = next->pivotZ + nextPoint->z - key->pivotZ - point->z;
            pz = d * state->step / steps + key->pivotZ + point->z;
            d = (next->rotX - key->rotX) & 0xFFF;
            if (d > 0x800) {
                d -= 0x1000;
            }
            rx = d * state->step / steps + key->rotX;
            d = (next->rotY - key->rotY) & 0xFFF;
            if (d > 0x800) {
                d -= 0x1000;
            }
            ry = d * state->step / steps + key->rotY;
            if (mode & CAMERA_PATH_SNAP) {
                pose->viewX = x0;
                pose->viewY = y0;
                pose->viewZ = z0;
                pose->pivotX = px;
                pose->pivotY = py;
                pose->pivotZ = pz;
                pose->rotX = rx;
                pose->rotY = ry;
                pose->unk20 = key->unk12;
            } else {
                pose->viewX += (x0 - pose->viewX) >> 2;
                pose->viewY += (y0 - pose->viewY) >> 2;
                pose->viewZ += (z0 - pose->viewZ) >> 2;
                pose->pivotX += (px - pose->pivotX) >> 2;
                pose->pivotY += (py - pose->pivotY) >> 2;
                pose->pivotZ += (pz - pose->pivotZ) >> 2;
                d = (rx - pose->rotX) & 0xFFF;
                if (d > 0x800) {
                    d -= 0x1000;
                }
                pose->rotX += d >> 2;
                d = (ry - pose->rotY) & 0xFFF;
                if (d > 0x800) {
                    d -= 0x1000;
                }
                pose->rotY += d >> 2;
                pose->unk20 = key->unk12;
            }
        }
    }
}

void* PathLinkDraw(
    PathHeader* path, PathPoint* point, VECTOR* origin, void* prim) {
    PathLink* link;
    PathHeader* target;
    PathPoint* dest;
    // Two points are used; the ROM's point holds four (0x20 bytes).
    SVECTOR line[4];
    s32 color;

    if (point->link < 0xFF) {
        link = &path->links[point->link];
        target = &g_Paths[link->path];
        dest = &target->points[link->point];
        line[0].vx = point->x - origin->vx;
        line[0].vy = point->y - origin->vy;
        line[0].vz = point->z - origin->vz;
        line[1].vx = dest->x - origin->vx;
        line[1].vy = dest->y - origin->vy;
        line[1].vz = dest->z - origin->vz;
        if (link->flags & PATH_LINK_FORWARD) {
            color = (link->flags & PATH_LINK_DOWN) ? 0x40 : 0x80;
        } else {
            color = (link->flags & PATH_LINK_DOWN) ? 0x4000 : 0x8000;
        }
        if (link->flags & PATH_LINK_DISABLED) {
            color |= 0x800000;
        }
        return AddLine3D(line, color, prim);
    }
    return prim;
}

#define SWAP(a, b)                                                             \
    {                                                                          \
        (a) = (a) ^ (b);                                                       \
        (b) = (a) ^ (b);                                                       \
        (a) = (a) ^ (b);                                                       \
    }

void PathsDraw(s32 all) {
    VECTOR pos;
    SVECTOR line[4];
    u32 colors[2];
    VECTOR out;
    PathHeader* path;
    PathPoint* point;
    u8* buf;
    LINE_F2* prim;
    s32 count;
    s32 i;
    u32 color;
    u32 other;

    if (g_Paths == NULL || g_PlayerData == NULL) {
        return;
    }
    count = g_PlayerData->pathState.pathIndex;
    if (all || count < 0) {
        count = 0;
    }
    color = 0x8080;
    other = 0x4040;
    colors[0] = 0x808000;
    colors[1] = 0x404000;
    path = &g_Paths[count];
    gte_SetRotMatrix(g_CameraMatrix);
    count = 1;
    if (all) {
        count = g_PathCount;
    }
    for (; count > 0; count--) {
        point = path->points;
        buf = HeapAllocTop(path->pointCount * 32 + 0xFF0);
        if (buf == NULL) {
            return;
        }
        prim = (LINE_F2*)(buf + path->pointCount * 32 + 0xFE0);
        for (i = 0; i < path->pointCount; i++) {
            pos.vx = point->x;
            pos.vy = point->y;
            pos.vz = point->z;
            RotateVectorLarge(&pos, &out);
            out.vx += g_CameraMatrix->t[0];
            out.vy += g_CameraMatrix->t[1];
            out.vz += g_CameraMatrix->t[2];
            gte_SetTransVector(&out);
            prim = PathLinkDraw(path, point, &pos, prim);
            if (i < path->pointCount - 1) {
                line[0].vx = point[0].x - pos.vx;
                line[0].vy = point[0].y - pos.vy;
                line[0].vz = point[0].z - pos.vz;
                line[1].vx = point[1].x - pos.vx;
                line[1].vy = point[1].y - pos.vy;
                line[1].vz = point[1].z - pos.vz;
                prim = AddLine3D(line, color, prim);
                line[0].vx = point[0].x - pos.vx;
                line[0].vy = point[0].y - pos.vy - point[0].ceilingHeight;
                line[0].vz = point[0].z - pos.vz;
                line[1].vx = point[1].x - pos.vx;
                line[1].vy = point[1].y - pos.vy - point[1].ceilingHeight;
                line[1].vz = point[1].z - pos.vz;
                prim = AddLine3D(line, colors[0], prim);
                point++;
                SWAP(color, other);
                SWAP(colors[0], colors[1]);
            }
        }
        prim++;
        if ((u8*)prim == buf + path->pointCount * 32 + 0xFF0) {
            HeapFree(buf);
        } else {
            HeapFreeDeferred(HeapShrinkFront(buf, prim));
        }
        path++;
    }
}

// The buffer fills from its end: frees it whole when nothing was written,
// else only its unused start (HeapShrinkFront).
static inline void PrimBufferRelease(u8* buf, u8* end, s32 size) {
    if (buf != NULL) {
        if (end == buf + size) {
            HeapFree(buf);
        } else {
            HeapFreeDeferred(HeapShrinkFront(buf, end));
        }
    }
}

// Draws the world instances listed by the camera key of the state's point,
// each with its own matrix, into a primitive buffer grown on demand.
void WorldRenderPathModels(PathState* state) {
    MATRIX mat;
    MATRIX camera;
    SVECTOR col;
    VECTOR low;
    PathHeader* path;
    CameraKey* key;
    CameraModelList* list;
    WorldInstance* inst;
    u16* index;
    u8* buf;
    u8* end;
    s32 size;
    s32 need;
    s16 count;

    buf = NULL;
    path = state->path;
    if (path == NULL) {
        return;
    }
    camera = *g_CameraMatrix;
    end = buf;
    size = 0;
    key = &path->cameraKeys[state->point];
    list = key->models;
    count = list->count;
    index = list->index;
    for (; count != 0; count--) {
        inst = &g_WorldInstances[*index++];
        need = g_WorldMeshes[inst->mesh]->faceCount;
        if (need == 0) {
            continue;
        }
        need *= 0x34;
        if (end - buf < need) {
            PrimBufferRelease(buf, end, size);
            size = need;
            if (size < 20000) {
                size = 20000;
            }
            buf = HeapAllocTop(size);
            if (buf == NULL) {
                return;
            }
            end = buf + size;
        }
        mat.t[0] = inst->t[0] >> 15;
        mat.t[1] = inst->t[1] >> 15;
        mat.t[2] = inst->t[2] >> 15;
        gte_ldlvl(mat.t);
        gte_llir_sf0();
        low.vx = inst->t[0] & 0x7FFF;
        low.vy = inst->t[1] & 0x7FFF;
        low.vz = inst->t[2] & 0x7FFF;
        gte_stlvnl(mat.t);
        gte_ldlvl(&low);
        gte_llir();
        mat.t[0] <<= 3;
        mat.t[1] <<= 3;
        mat.t[2] <<= 3;
        gte_stlvnl(&low);
        mat.t[0] += low.vx;
        mat.t[1] += low.vy;
        mat.t[2] += low.vz;
        col.vx = inst->m[0][0];
        col.vy = inst->m[1][0];
        col.vz = inst->m[2][0];
        gte_ldv0(&col);
        gte_llv0();
        col.vx = inst->m[0][1];
        col.vy = inst->m[1][1];
        col.vz = inst->m[2][1];
        mat.t[0] += camera.t[0];
        gte_stclmv(&mat.m[0][0]);
        gte_ldv0(&col);
        gte_llv0();
        col.vx = inst->m[0][2];
        col.vy = inst->m[1][2];
        col.vz = inst->m[2][2];
        mat.t[1] += camera.t[1];
        gte_stclmv(&mat.m[0][1]);
        gte_ldv0(&col);
        gte_llv0();
        mat.t[2] += camera.t[2];
        gte_stclmv(&mat.m[0][2]);
        gte_SetRotMatrix(&mat);
        gte_SetTransMatrix(&mat);
        end = WorldRenderModel(end, g_WorldMeshes[inst->mesh],
                               g_InstanceColors + inst->colorOffset);
    }
    PrimBufferRelease(buf, end, size);
}
