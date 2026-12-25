// SPDX-License-Identifier: AGPL-3.0-or-later
// The solid module (ApproxDist3d to EntitySolidDome): see solid.h.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "physics.h"
#include "world.h"
#include "path.h"
#include "solid.h"
#include "script_native.h"

// Approximate length of `v`: its largest absolute component plus 5/16 of the
// middle one and 1/4 of the smallest.
s32 ApproxDist3d(VECTOR* v) {
    s32 x;
    s32 y;
    s32 z;
    s32 t;

    x = v->vx;
    if (x < 0) {
        x = -x;
    }
    y = v->vy;
    if (y < 0) {
        y = -y;
    }
    z = v->vz;
    if (z < 0) {
        z = -z;
    }
    if (z < y) {
        if (x < z) {
            t = z;
            z = y;
            y = t;
        } else if (y < x) {
            t = z;
            z = x;
            x = t;
        } else {
            t = z;
            z = y;
            y = x;
            x = t;
        }
    } else if (z < x) {
        t = z;
        z = x;
        x = y;
        y = t;
    } else if (y < x) {
        t = y;
        y = x;
        x = t;
    }
    return z + ((y * 5) >> 4) + (x >> 2);
}

// ApproxDist2d of `b - a` in the xz plane, negative when `b` is behind `a` on
// a path of angle `angle` (toward smaller distance): the side
// PathStateMeasure calls -1.
s32 SignedDist2d(VECTOR* a, VECTOR* b, s32 angle) {
    s32 dx = b->vx - a->vx;
    s32 dz = b->vz - a->vz;
    s32 dist = ApproxDist2d(dx, dz);
    s32 sinCos = g_SinCosTable[-angle & 0xFFF];
    s32 sine = sinCos >> 16;
    s32 cosine = (s16)sinCos;

    dx >>= 12;
    dz >>= 12;
    if (dx * (sine >> 4) - dz * (cosine >> 4) < 0) {
        dist = -dist;
    }
    return dist;
}

// `solid`'s box, from `top` to `bottom`, stops `other`'s box, which met it:
// `other` lands on the top (1), or is stopped from below or pushed out to a
// side (0). An attack box passes through.
s32 EntitySolidCollide(Entity* solid, Entity* other, s32 top, s32 bottom) {
    VECTOR center;
    VECTOR size;
    VECTOR otherCenter;
    VECTOR otherPrev;
    VECTOR otherSize;
    EntityData* otherData;
    CollisionBox* otherBox;
    EntityData* data;
    CollisionBox* box;
    s32 dist;
    s32 dist2;
    s32 limit;
    s32 landY;

    otherData = other->data;
    otherBox = otherData->contactBox;
    data = solid->data;
    box = data->contactBox;
    if (otherBox->type == BOX_ATTACK) {
        return 0;
    }
    // The original stores the y members though nothing reads them
    // (SignedDist2d reads x and z).
    center.vx = (box->bounds.max[0] >> 1) + (box->bounds.min[0] >> 1);
    center.vy = (box->bounds.max[1] >> 1) + (box->bounds.min[1] >> 1);
    center.vz = (box->bounds.max[2] >> 1) + (box->bounds.min[2] >> 1);
    size.vx = box->bounds.max[0] - box->bounds.min[0];
    size.vy = box->bounds.max[1] - box->bounds.min[1];
    otherCenter.vx =
        (otherBox->bounds.max[0] >> 1) + (otherBox->bounds.min[0] >> 1);
    otherCenter.vy =
        (otherBox->bounds.max[1] >> 1) + (otherBox->bounds.min[1] >> 1);
    otherCenter.vz =
        (otherBox->bounds.max[2] >> 1) + (otherBox->bounds.min[2] >> 1);
    otherSize.vx = otherBox->bounds.max[0] - otherBox->bounds.min[0];
    otherSize.vy = otherBox->bounds.max[1] - otherBox->bounds.min[1];
    dist = SignedDist2d(&center, &otherCenter, otherData->pathState.angle);
    // The actor the Rig holds is sorted by its centre less its own and the
    // solid's motion this frame, and pushed out by the whole overlap instead
    // of half.
    if (other == g_RigHeldActor) {
        otherPrev.vx =
            ((otherBox->bounds.max[0] >> 1) + (otherBox->bounds.min[0] >> 1)) -
            otherData->props.velocity[0].motion -
            data->props.velocity[0].motion;
        otherPrev.vy =
            (otherBox->bounds.max[1] >> 1) + (otherBox->bounds.min[1] >> 1);
        otherPrev.vz =
            ((otherBox->bounds.max[2] >> 1) + (otherBox->bounds.min[2] >> 1)) -
            otherData->props.velocity[2].motion -
            data->props.velocity[2].motion;
        dist2 = SignedDist2d(&center, &otherPrev, otherData->pathState.angle);
    } else {
        dist2 = dist;
    }

    // `limit` is assigned inside the tests, here and below: assigned before
    // the `if`, its load and subtract move above the width tests.
    if (dist + (otherSize.vx >> 2) <= (size.vx >> 1) &&
        dist - (otherSize.vx >> 2) >= (-size.vx >> 1) &&
        ((top >= (limit = otherBox->bounds.max[1] - (otherSize.vy >> 2)) &&
          ((otherData->props.prevFlags & PROPS_ON_SOLID) ||
           otherData->props.velocity[1].speed >=
               data->props.velocity[1].speed)) ||
         (limit - otherData->props.velocity[1].motion <=
              top - data->props.velocity[1].motion &&
          otherData->props.velocity[1].speed >=
              data->props.velocity[1].speed))) {
        data->props.flags |= PROPS_CONTACT_ABOVE;
        if (other == g_PlayerEntity) {
            data->props.flags |= 0x80000000;
        }
        if (otherData->props.flags & 0x1000) {
            return 0;
        }
        otherData->props.flags |= PROPS_CONTACT_BELOW | PROPS_ON_SOLID;
        landY = top + g_Gravity * 2;
        otherData->props.velocity[1].moveAdd +=
            (landY - otherBox->bounds.max[1]) >> 1;
        if (otherData->classId == 0x63) {
            otherData->props.velocity[1].moveAdd +=
                (landY - otherBox->bounds.max[1]) >> 2;
        }
        if (otherData->props.velocity[1].motion >
            data->props.velocity[1].motion) {
            otherData->props.velocity[1].speed = FixedMulShift(
                otherData->props.velocity[1].speed, otherData->props.bounce, 8);
            if (-g_Gravity * 2 < otherData->props.velocity[1].speed) {
                otherData->props.velocity[1].speed = 0;
            }
        }
        if (otherData->props.edgeSolid != solid &&
            ((otherData->props.edgeFlags & 1) ||
             !(data->props.edgeFlags & 0xC))) {
            return 1;
        }
        otherData->props.edgeSolid = solid;
        otherData->props.edgeSolidGeneration = data->generation;
        otherData->props.edgeFlags |= 2;
        if (dist > 0) {
            otherData->props.edgeSide = -1;
        } else {
            otherData->props.edgeSide = 1;
        }
        if (dist + (otherSize.vx >> 1) + (otherSize.vx >> 2) > (size.vx >> 1) &&
            (data->props.edgeFlags & 8)) {
            otherData->props.edgeFlags |= 0x20;
        }
        if (dist - (otherSize.vx >> 1) - (otherSize.vx >> 2) <
                (-size.vx >> 1) &&
            (data->props.edgeFlags & 4)) {
            otherData->props.edgeFlags |= 0x10;
        }
        if (dist + (otherSize.vx >> 3) > (size.vx >> 1) &&
            (data->props.edgeFlags & 8)) {
            otherData->props.edgeFlags |= 0x80;
        }
        if (dist - (otherSize.vx >> 3) < (-size.vx >> 1) &&
            (data->props.edgeFlags & 4)) {
            otherData->props.edgeFlags |= 0x40;
        }
        return 1;
    }

    if (!(dist + (otherSize.vx >> 3) > (size.vx >> 1) &&
          (data->props.edgeFlags & 8)) &&
        !(dist - (otherSize.vx >> 3) < (-size.vx >> 1) &&
          (data->props.edgeFlags & 4)) &&
        !(otherData->props.edgeSolid == solid &&
          (otherData->props.edgeFlags & 1)) &&
        !((limit = otherBox->bounds.min[1] + (otherSize.vy >> 2)) < bottom &&
          limit - otherData->props.velocity[1].motion <
              bottom - data->props.velocity[1].motion) &&
        otherData->props.velocity[1].speed <= data->props.velocity[1].speed) {
        data->props.flags |= PROPS_CONTACT_BELOW;
        otherData->props.flags |= PROPS_CONTACT_ABOVE;
        if (data->props.velocity[1].speed > 0x40000) {
            otherData->props.flags |= 0x04000000;
        }
        if (otherData->props.flags & 0xC1000) {
            return 0;
        }
        if (otherData->props.prevFlags & PROPS_ON_SOLID) {
            return 0;
        }
        otherData->props.velocity[1].moveAdd +=
            bottom - otherBox->bounds.min[1];
        if (otherData->props.velocity[1].speed <
            data->props.velocity[1].speed) {
            otherData->props.velocity[1].speed = data->props.velocity[1].speed;
        }
        return 0;
    }

    if (dist2 <= 0) {
        data->props.flags |= PROPS_CONTACT_BEHIND;
        otherData->props.flags |= PROPS_CONTACT_AHEAD;
        if ((otherData->props.edgeSolid == solid ||
             !(otherData->props.edgeFlags & 1)) &&
            (data->props.edgeFlags & 4)) {
            otherData->props.edgeSolid = solid;
            otherData->props.edgeSolidGeneration = data->generation;
            otherData->props.edgeSide = 1;
            otherData->props.edgeFlags |= 0x42;
        } else {
            if ((otherData->props.flags | otherData->props.prevFlags) &
                0x1000) {
                return 0;
            }
            if (data->props.flags & 0x8000) {
                return 0;
            }
            if (-dist < (size.vx + otherSize.vx) >> 1) {
                if (other == g_RigHeldActor) {
                    otherData->props.velocity[0].moveAdd -=
                        (otherSize.vx >> 1) + (size.vx >> 1) + dist;
                } else {
                    otherData->props.velocity[0].moveAdd -=
                        ((otherSize.vx >> 1) + (size.vx >> 1) + dist) >> 1;
                }
            }
        }
    } else {
        data->props.flags |= PROPS_CONTACT_AHEAD;
        otherData->props.flags |= PROPS_CONTACT_BEHIND;
        if ((otherData->props.edgeSolid == solid ||
             !(otherData->props.edgeFlags & 1)) &&
            (data->props.edgeFlags & 8)) {
            otherData->props.edgeSolid = solid;
            otherData->props.edgeSolidGeneration = data->generation;
            otherData->props.edgeSide = -1;
            otherData->props.edgeFlags |= 0x82;
        } else {
            if ((otherData->props.flags | otherData->props.prevFlags) &
                0x1000) {
                return 0;
            }
            if (data->props.flags & 0x8000) {
                return 0;
            }
            if (dist < (size.vx + otherSize.vx) >> 1) {
                if (other == g_RigHeldActor) {
                    otherData->props.velocity[0].moveAdd +=
                        (otherSize.vx >> 1) + (size.vx >> 1) - dist;
                } else {
                    otherData->props.velocity[0].moveAdd +=
                        ((otherSize.vx >> 1) + (size.vx >> 1) - dist) >> 1;
                }
            }
        }
    }
    return 0;
}

// A flat top, which carries what stands on it.
void EntitySolidFlat(Entity* solid, Entity* other) {
    EntityData* data = solid->data;
    CollisionBox* box = data->contactBox;
    EntityData* otherData = other->data;

    if (EntitySolidCollide(
            solid, other, box->bounds.min[1], box->bounds.max[1])) {
        otherData->props.slope = 0;
        if ((otherData->props.flags & 0x81000) == 0x80000) {
            otherData->props.velocity[0].moveAdd +=
                data->props.velocity[0].speed;
            otherData->props.velocity[1].moveAdd +=
                data->props.velocity[1].speed;
        }
    }
}

// A rounded top: at path distance d from the solid (measured into its own
// target record) it is r (1 - cos(0x400 d / r)) lower, r the box's half
// width, and a lander gets that angle as its slope.
void EntitySolidDome(Entity* solid, Entity* other) {
    EntityData* data = solid->data;
    EntityData* otherData = other->data;
    s32 distance = PathStateMeasure(
        &data->pathState, &otherData->pathState, &data->target);
    CollisionBox* box = data->contactBox;
    s32 halfWidth = (box->bounds.max[0] - box->bounds.min[0]) >> 13;
    s32 angle = (((distance >> 12) << 10) / halfWidth) & 0xFFF;

    if (EntitySolidCollide(solid, other,
                           box->bounds.min[1] + (halfWidth << 12) -
                               (s16)g_SinCosTable[angle] * halfWidth,
                           box->bounds.max[1])) {
        otherData->props.slope = angle;
    }
}
