// SPDX-License-Identifier: AGPL-3.0-or-later
// The physics module (RotAxisInit to ClampAbs): an entity's props block, filled
// from its VCIB record, its rotation axes, and its velocity, free or along a
// path.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "physics.h"
#include "actor.h"
#include "script_native.h"

static SurfacePhysics s_SurfacePhysics[SURFACE_COUNT] = {
    {0x10000, 0x10000, 0x3333, 0x4CCC, NULL},         // 0
    {0x1999, 0x1999, 0x147, 0x147, NULL},             // 1 ICY
    {0x20000, 0x20000, 0x51E, 0x51E, NULL},           // 2 STICKY
    {0xCCCC, 0xCCCC, 0x147, 0x147, NULL},             // 3 SNOW
    {0x10000, 0x10000, 0x3333, 0x4CCC, NULL},         // 4 DEATH FLOOR
    {0x4000, 0x4000, 0x147, 0x147, SurfaceSlopePush}, // 5
    {0x4000, 0x4000, 0x147, 0x147, SurfaceSlopePush}, // 6
    {0x4000, 0x4000, 0x147, 0x147, SurfaceSlopePush}, // 7 WATER
    {0x10000, 0x4000, 0x3D7, 0, SurfaceSlide},        // 8 SLIDE
    {0x10000, 0x10000, 0x28F, 0x28F, NULL},           // 9 DEATH FALL
    {0x10000, 0x10000, 0x28F, 0x28F, NULL},           // 10 AIR
};

s32 g_Gravity = 0x20000;

void RotAxisInit(RotAxis* axis) {
    axis->accel = 11;
    axis->maxSpeed = 56;
    axis->flags = 0;
    axis->angle = 0;
    axis->target = 0;
    axis->speed = 0;
    axis->damping = 40;
}

void EntityPropsInit(EntityProps* props) {
    props->flags = PROPS_ON_GROUND | PROPS_SURFACE_PHYSICS | PROPS_PATH_YAW |
                   PROPS_HITS_GROUND | PROPS_COLLIDABLE | PROPS_BUILD_MATRIX |
                   PROPS_POINTS | PROPS_TURN_SCALED;
    props->state = 1;
    props->facing = 1;
    props->turnRate = 0x80;
    props->hurtTimer = 0;
    props->facingAngle = 0;
    props->facingTarget = 0;
    props->turnSpeed = 0;
    props->oscAmplitude[0] = 0;
    props->oscAmplitude[1] = 0;
    props->oscAmplitude[2] = 0;
    props->oscPhase[0] = 0;
    props->oscPhase[1] = 0;
    props->oscPhase[2] = 0;
    props->fallDistance = 0;
    props->velocity[0].speed = 0;
    props->velocity[1].speed = 0;
    props->velocity[2].speed = 0;
    props->velocity[0].targetSpeed = 0;
    props->velocity[1].targetSpeed = 0;
    props->velocity[2].targetSpeed = 0;
    props->velocity[0].maxSpeed = 0x320000;
    props->velocity[1].maxSpeed = 0x320000;
    props->velocity[2].maxSpeed = 0x320000;
    props->velocity[0].speedAdd = 0;
    props->velocity[1].speedAdd = 0;
    props->velocity[2].speedAdd = 0;
    props->velocity[0].moveAdd = 0;
    props->velocity[1].moveAdd = 0;
    props->velocity[2].moveAdd = 0;
    props->velocity[0].motion = 0;
    props->velocity[1].motion = 0;
    props->velocity[2].motion = 0;
    RotAxisInit(&props->rot[0]);
    RotAxisInit(&props->rot[1]);
    RotAxisInit(&props->rot[2]);
    props->clipCurrent = -1;
    props->clipRequest = -1;
    props->clipSlopeNeg = -1;
    props->clipSlopePos = -1;
    props->ledge.pathIndex = 0xFFFF;
    props->velocity[0].oscOffset = 0;
    props->velocity[1].oscOffset = 0;
    props->velocity[2].oscOffset = 0;
    props->velocity[0].oscApplied = 0;
    props->velocity[1].oscApplied = 0;
    props->velocity[2].oscApplied = 0;
    props->shadowWidth = 0x200;
    props->shadowLength = 0x200;
    props->edgeFlags = 0;
}

void EntityInitFromVcib(EntityProps* props, VcibRecord* rec) {
    props->targetPeriod = rec->targetPeriod;
    props->targetTimer = 1;
    props->moveSpeed = FIXED(rec->moveSpeed);
    props->moveSpeedY = FIXED(rec->moveSpeedY);
    props->jumpSpeed = FIXED(rec->jumpSpeed);
    props->slopeSpeedNeg = rec->slopeSpeedNeg;
    props->slopeSpeedPos = rec->slopeSpeedPos;
    props->accel = FIXED(rec->accel);
    props->decel = FIXED(rec->decel);
    props->accelY = FIXED(rec->accelY);
    props->decelY = FIXED(rec->decelY);
    props->unk2C = rec->unk28;
    props->gravityScale = rec->gravityScale;
    props->bounce = rec->bounce;
    props->scale = rec->scale;
    props->axisScale[0] = rec->scale;
    props->axisScale[1] = rec->scale;
    props->axisScale[2] = rec->scale;
    props->axisScaleStep[0] = 0;
    props->axisScaleStep[1] = 0;
    props->axisScaleStep[2] = 0;
    props->axisScaleTarget[0] = props->axisScale[0];
    props->axisScaleTarget[1] = props->axisScale[1];
    props->axisScaleTarget[2] = props->axisScale[2];
    props->width = rec->width * rec->scale >> 8;
    props->height = rec->height * rec->scale >> 8;
    props->unk38 = rec->unk36;
    props->hitPoints = rec->hitPoints;
    props->attack = rec->attack;
    props->grabFlags = rec->grabFlags;
    props->heldImpactDamage = rec->heldImpactDamage;
    props->ignoreLists = rec->ignoreLists;
    EntityPropsInit(props);
}

void RotAxisStep(RotAxis* axis) {
    u16 flags = axis->flags;
    s32 target;
    s32 speed;
    s32 angle;
    s32 step;
    s32 diff;
    s32 sine;

    if (!(flags & ROT_ACTIVE)) {
        return;
    }
    target = axis->target;
    speed = axis->speed;
    angle = axis->angle;
    step = axis->accel;
    if (flags & ROT_SPIN) {
        if (speed < target) {
            speed += step;
            if (target < speed) {
                speed = target;
            }
        } else if (target < speed) {
            speed -= step;
            if (speed < target) {
                speed = target;
            }
        }
        angle += speed;
    } else {
        if (flags & ROT_CAMERA_ROLL) {
            target -= g_CameraData->roll;
        }
        diff = ((target - angle + 0x800) & 0xFFF) - 0x800;
        if ((flags & ROT_PENDULUM) && step != 0) {
            sine = g_SinCosTable[diff & 0xFFF] >> 16;
            step = FixedMulShift(step, ABS(sine), 12);
            if (step <= 0) {
                step = 1;
            }
        }
        if (diff < 0) {
            speed -= step;
            if (speed < -axis->maxSpeed) {
                speed = -axis->maxSpeed;
            }
            angle += speed;
            if (axis->damping != 0) {
                speed = FixedMulShift(speed, axis->damping, 12);
            } else if (!(diff < speed) && (flags & ROT_STOP_AT_TARGET)) {
                angle = target;
                speed = 0;
            }
        } else if (diff > 0) {
            speed += step;
            if (axis->maxSpeed < speed) {
                speed = axis->maxSpeed;
            }
            angle += speed;
            if (axis->damping != 0) {
                speed = FixedMulShift(speed, axis->damping, 12);
            } else if (!(speed < diff) && (flags & ROT_STOP_AT_TARGET)) {
                angle = target;
                speed = 0;
            }
        } else if (!(flags & ROT_STOP_AT_TARGET)) {
            angle += speed;
        }
    }
    axis->speed = speed;
    axis->angle = angle;
}

void EntityPropsTick(Entity* ent) {
    EntityData* data = ent->data;
    s32 i;

    data->pathState.flags.half[1] = data->pathState.flags.half[0];
    data->pathState.flags.half[0] &= ~(PATH_STATE_AT_END | PATH_STATE_AT_START);
    data->props.prevFlags = data->props.flags;
    data->props.edgeFlags &= ~(EDGE_FOUND | EDGE_NEAR_BACK | EDGE_NEAR_FRONT |
                               EDGE_AT_BACK | EDGE_AT_FRONT);
    for (i = 0; i < 3; i++) {
        if (data->props.oscAmplitude[i] != 0) {
            data->props.velocity[i].oscOffset =
                (s16)(g_SinCosTable[data->props.oscPhase[i] & 0xFFF] >> 16) *
                data->props.oscAmplitude[i];
            data->props.oscPhase[i] =
                (data->props.oscPhase[i] + data->props.oscStep[i]) & 0xFFF;
        }
    }
    if (data->props.hurtTimer > 0) {
        data->props.hurtTimer--;
    }
    RotAxisStep(&data->props.rot[0]);
    RotAxisStep(&data->props.rot[1]);
    RotAxisStep(&data->props.rot[2]);
    for (i = 0; i < 3; i++) {
        if (data->props.axisScale[i] < data->props.axisScaleTarget[i]) {
            data->props.axisScale[i] += data->props.axisScaleStep[i];
            if (data->props.axisScaleTarget[i] < data->props.axisScale[i]) {
                data->props.axisScale[i] = data->props.axisScaleTarget[i];
            }
        } else if (data->props.axisScaleTarget[i] < data->props.axisScale[i]) {
            data->props.axisScale[i] -= data->props.axisScaleStep[i];
            if (data->props.axisScale[i] < data->props.axisScaleTarget[i]) {
                data->props.axisScale[i] = data->props.axisScaleTarget[i];
            }
        }
    }
    data->props.anchor[0] = ent->matrix.t[0];
    data->props.anchor[1] = ent->matrix.t[1] - (data->props.height << 10) -
                            (data->props.height << 11);
    data->props.anchor[2] = ent->matrix.t[2];
}

void EntityListsPropsTick(void) {
    s32 i = 0;
    Entity** p = g_EntityLists;

    do {
        Entity* node = *p;

        if (node != NULL) {
            do {
                EntityPropsTick(node);
                node = node->next;
            } while (node != NULL);
        }

        i++;
        p++;
    } while (i < ENTITY_LIST_COUNT);
}

// With PROPS_ON_GROUND, pushes the x speed by `delta`, stopping at `limit`
// in the direction of the push.
void PhysicsPushX(EntityData* data, s32 delta, s32 limit) {
    s32 value;
    s32 over;

    if (data->props.flags & PROPS_ON_GROUND) {
        value = data->props.velocity[0].speed + delta;
        data->props.velocity[0].speed = value;
        if (delta < 0) {
            limit = -limit;
            over = value < limit;
        } else {
            over = limit < value;
        }
        if (over) {
            data->props.velocity[0].speed = limit;
        }
    }
}

// The hook of surfaces 5 to 7: pushes the x speed by the path's slope.
void SurfaceSlopePush(EntityData* data) {
    // `delta` apart from an s16 `angle`: updated in place, or with an s32
    // `angle`, the branch delay slot stays empty.
    s16 angle = data->pathState.slope;
    s32 delta;

    if (angle > 0x800) {
        delta = angle - 0x1000;
    } else {
        delta = angle;
    }
    PhysicsPushX(data, delta << 8, 0x100000);
}

// The hook of surface 8 (SLIDE): adds the path's slope times 0xB0 to the
// x and y velocity offsets.
void SurfaceSlide(EntityData* data) {
    s32 angle;

    if ((data->props.flags & PROPS_ON_GROUND) &&
        (data->props.state != WEX_STATE_HANG_EDGE)) {
        angle = data->pathState.slope;
        if (angle > 0x800) {
            angle -= 0x1000;
        }

        // `angle` also takes the product: the ROM copies it back to $a0.
        angle = FixedMulShift(angle, 0xB000, 8);
        data->props.velocity[0].speedAdd += angle;
        data->props.velocity[1].moveAdd += angle;
    }
}

// Approach and ClampAbs are inline (not static): PhysicsVelocityFree and
// PhysicsVelocityPath expand them, and GCC emits their uncalled out-of-line
// copies at the end of the file, which is where the ROM has them.
inline s32 Approach(s32 value, s32 target, s32 step) {
    s32 next = value;

    if (value < target) {
        next = value + step;
        if (target < next) {
            next = target;
        }
    } else if (target < value) {
        next = value - step;
        if (next < target) {
            next = target;
        }
    }
    return next;
}

inline s32 ClampAbs(s32 value, s32 limit) {
    s32 clamped = value;

    if (limit < value) {
        clamped = limit;
    } else if (value < -limit) {
        clamped = -limit;
    }
    return clamped;
}

void PhysicsVelocityFree(EntityData* data) {
    s32 step;
    s32 x;
    s32 y;
    s32 z;

    x = data->props.velocity[0].speed;
    if (data->props.flags & PROPS_DRIVE_X) {
        if (data->props.velocity[0].targetSpeed == 0) {
            step = data->props.decel;
        } else {
            step = data->props.accel;
        }
        x = Approach(x, data->props.velocity[0].targetSpeed, step);
    }
    x = ClampAbs(x, data->props.velocity[0].maxSpeed);
    y = data->props.velocity[1].speed;
    if (data->props.flags & PROPS_DRIVE_Y) {
        if (data->props.velocity[1].targetSpeed == 0) {
            step = data->props.decelY;
        } else {
            step = data->props.accelY;
        }
        y = Approach(y, data->props.velocity[1].targetSpeed, step);
    }
    if (!(data->props.flags & (PROPS_ON_GROUND | PROPS_ON_SOLID))) {
        y += FixedMulShift(data->props.gravityScale, g_Gravity, 8);
    }
    y = ClampAbs(y, data->props.velocity[1].maxSpeed);
    z = data->props.velocity[2].speed;
    if (data->props.flags & PROPS_DRIVE_Z) {
        if (data->props.velocity[2].targetSpeed == 0) {
            step = data->props.decel;
        } else {
            step = data->props.accel;
        }
        z = Approach(z, data->props.velocity[2].targetSpeed, step);
    }
    z = ClampAbs(z, data->props.velocity[2].maxSpeed);
    if (!(data->props.flags & PROPS_NO_PUSH)) {
        x += data->props.velocity[0].speedAdd;
        y += data->props.velocity[1].speedAdd;
        z += data->props.velocity[2].speedAdd;
    }
    data->props.velocity[0].speed = x;
    data->props.velocity[1].speed = y;
    data->props.velocity[2].speed = z;
    x += data->props.velocity[0].moveAdd;
    y += data->props.velocity[1].moveAdd;
    z += data->props.velocity[2].moveAdd;
    data->props.velocity[0].motion = x;
    data->props.velocity[1].motion = y;
    data->props.velocity[2].motion = z;
    data->pathState.x += x;
    data->pathState.y += y;
    data->pathState.z += z;
    data->props.velocity[0].oscApplied = data->props.velocity[0].oscOffset;
    data->props.velocity[1].oscApplied = data->props.velocity[1].oscOffset;
    data->props.velocity[2].oscApplied = data->props.velocity[2].oscOffset;
}

void PhysicsVelocityPath(EntityData* data) {
    SurfacePhysics* entry;
    s16 delta;
    s32 diff;
    s32 newDiff;
    s32 angle;
    s32 speed;
    s32 accel;
    s32 friction;
    s32 step;
    s32 decelStep;
    s32 x;
    s32 y;
    s32 z;
    s32 gravity;

    if (!(data->props.flags & PROPS_ON_SOLID)) {
        data->props.slope = data->pathState.slope;
    }
    if ((data->props.flags & PROPS_TURN_MODE) == PROPS_TURN_EASED) {
        data->props.turnSpeed = delta =
            data->props.facingTarget - data->props.facingAngle;
        if (delta > 0x800) {
            data->props.turnSpeed = delta - 0x1000;
        } else if (delta < -0x800) {
            data->props.turnSpeed = delta + 0x1000;
        }
        data->props.turnSpeed =
            FixedMulShift(data->props.turnSpeed, data->props.turnRate, 12);
    }
    diff = (data->props.facingAngle - data->props.facingTarget) & 0xFFF;
    data->props.facingAngle =
        (data->props.facingAngle + data->props.turnSpeed) & 0xFFF;
    newDiff = (data->props.facingAngle - data->props.facingTarget) & 0xFFF;
    if ((diff < 0x800 && newDiff >= 0x800) ||
        (diff > 0x800 && newDiff <= 0x800)) {
        data->props.turnSpeed = 0;
        data->props.facingAngle = data->props.facingTarget;
    }

    if (data->props.flags & (PROPS_ON_GROUND | PROPS_ON_SOLID)) {
        if ((data->props.flags & PROPS_ON_SOLID) ||
            data->pathState.surface >= SURFACE_COUNT) {
            entry = s_SurfacePhysics;
        } else {
            entry = &s_SurfacePhysics[data->pathState.surface];
        }
        if (data->props.facing == -1) {
            angle = -data->props.slope & 0xFFF;
        } else {
            angle = data->props.slope & 0xFFF;
        }
        speed = 0x100;
        if (angle <= 0x400) {
            diff = data->props.slopeSpeedPos - 0x100;
            speed += (diff * angle) >> 9;
            diff = entry->accelSlope - entry->accel;
            accel = ((diff * angle) >> 9) + entry->accel;
            diff = entry->frictionSlope - entry->friction;
            friction = ((diff * angle) >> 9) + entry->friction;
        } else if (angle >= 0xC00) {
            angle = -angle & 0xFFF;
            diff = data->props.slopeSpeedNeg - 0x100;
            speed = ((diff * angle) >> 9) + 0x100;
            diff = entry->accelSlope - entry->accel;
            accel = ((diff * angle) >> 9) + entry->accel;
            diff = entry->frictionSlope - entry->friction;
            friction = ((diff * angle) >> 9) + entry->friction;
        } else {
            entry = &s_SurfacePhysics[SURFACE_AIR];
            accel = entry->accel;
            friction = entry->friction;
        }
        speed = FixedMulShift(data->props.velocity[0].targetSpeed, speed, 8);
        if ((data->props.flags & PROPS_SURFACE_PHYSICS) &&
            entry->hook != NULL) {
            entry->hook(data);
        }
    } else {
        entry = &s_SurfacePhysics[SURFACE_AIR];
        speed = data->props.velocity[0].targetSpeed;
        accel = entry->accel;
        friction = entry->friction;
    }
    if (data->props.flags & PROPS_SURFACE_PHYSICS) {
        step = FixedMulShift(data->props.accel, accel, 16);
        decelStep = FixedMulShift(data->props.decel, accel, 16);
    } else {
        step = data->props.accel;
        decelStep = data->props.decel;
    }

    x = data->props.velocity[0].speed;
    if (data->props.flags & PROPS_DRIVE_X) {
        data->props.flags &= ~PROPS_DRIVE_X;
        if (speed == 0) {
            step = decelStep;
        }
        x = Approach(x, data->props.velocity[0].targetSpeed, step);
    }
    x = ClampAbs(x, data->props.velocity[0].maxSpeed);
    if (data->props.flags & PROPS_SURFACE_PHYSICS) {
        x -= FixedMulShift(x, friction, 16);
    }

    z = data->props.velocity[2].speed;
    if (data->props.flags & PROPS_DRIVE_Z) {
        data->props.flags &= ~PROPS_DRIVE_Z;
        z = Approach(z, data->props.velocity[2].targetSpeed, step);
    }
    z = ClampAbs(z, data->props.velocity[2].maxSpeed);
    if (data->props.flags & PROPS_SURFACE_PHYSICS) {
        z -= FixedMulShift(z, friction, 16);
    }

    y = data->props.velocity[1].speed;
    if (data->props.flags & PROPS_DRIVE_Y) {
        if (data->props.velocity[1].targetSpeed == 0) {
            step = data->props.decelY;
        } else {
            step = data->props.accelY;
        }
        y = Approach(y, data->props.velocity[1].targetSpeed, step);
    }
    y = ClampAbs(y, data->props.velocity[1].maxSpeed);
    gravity = (data->props.gravityScale * g_Gravity) >> 8;
    if ((data->pathState.groundY - data->pathState.y > 0 ||
         data->pathState.surface == SURFACE_DEATH_FALL) &&
        !(data->props.flags & PROPS_ON_SOLID)) {
        y += gravity;
    }

    if (!(data->props.flags & PROPS_NO_PUSH)) {
        x += data->props.velocity[0].speedAdd;
        y += data->props.velocity[1].speedAdd;
        z += data->props.velocity[2].speedAdd;
    }
    data->props.velocity[0].speed = x;
    data->props.velocity[1].speed = y;
    data->props.velocity[2].speed = z;
    x += data->props.velocity[0].moveAdd;
    y += data->props.velocity[1].moveAdd;
    z += data->props.velocity[2].moveAdd;
    data->props.velocity[0].motion = x;
    data->props.velocity[1].motion = y;
    data->props.velocity[2].motion = z;
}

void EntityUpdateVelocity(Entity* ent) {
    EntityData* data = ent->data;

    if (data->props.flags & PROPS_ON_PATH) {
        PhysicsVelocityPath(data);
    } else {
        PhysicsVelocityFree(data);
    }
}

void EntityListsUpdateVelocity(void) {
    s32 i = 0;
    Entity** p = g_EntityLists;

    do {
        Entity* node = *p;

        if (node != NULL) {
            do {
                EntityUpdateVelocity(node);
                node = node->next;
            } while (node != NULL);
        }

        i++;
        p++;
    } while (i < ENTITY_LIST_COUNT);
}
