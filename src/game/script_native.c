// SPDX-License-Identifier: AGPL-3.0-or-later
// The script_native module (EntityPointersClear to ScriptNativeDispatch): see
// script_native.h.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "gte.h"
#include "prim.h"
#include "frame.h"
#include "heap.h"
#include "music.h"
#include "camera.h"
#include "rng.h"
#include "path.h"
#include "world.h"
#include "collision_box.h"
#include "text.h"
#include "sprite_table.h"
#include "particle.h"
#include "solid.h"
#include "actor.h"
#include "entity_event.h"
#include "script_native.h"
#include "script.h"
#include "trigger.h"
#include "beam_trail.h"
#include "entity_point.h"
#include "sound.h"
#include "particle_fx.h"
#include "hud.h"
#include "results.h"
#include "script_globals.h"

static Particle* s_LastParticle;
// Never written: the particles of NativeDarkGlow do not move.
static s32 s_DarkGlowVelocity[3];
Entity* g_RigHeldActor;
u8 g_CheckpointPath[1];
s16 g_CheckpointStep[1];
s32 g_RigCableTarget;
s16 g_CheckpointPoint[1];

// The beam's aim (4096 a turn, 0 straight up) for the BUTTON_DPAD bits of
// g_Pads[0].buttons, with Wex facing left (props.facing -1) or right.
static s16 s_RigAimFacingLeft[16] = {
    -0x400, 0x0,   -0x600, -0x400, -0x400, -0x200, -0x600, -0x400,
    0x400,  0x200, 0x600,  0x400,  0x0,    0x0,    -0x600, -0x400};

static s16 s_RigAimFacingRight[16] = {
    0x400, 0x0,   0x600, 0x400, -0x400, -0x200, -0x600, 0x400,
    0x400, 0x200, 0x600, 0x400, 0x0,    0x0,    0x600,  0x400};

// WEAPON1 (the missiles) and BEAMBOX (the grenades); MISSILE1 and WEAPON1
// again with the ride levels' ammo words (vars.homingAmmo, missileAmmo), which
// RideReset sets; two entries with no class.
Weapon g_Weapons[WEAPON_COUNT] = {
    {ACTOR_CLASS_WEAPON1, 0x48, 0x3D, 0x10},
    {ACTOR_CLASS_BEAMBOX, 0x47, 0x3E, 0x0},
    {ACTOR_CLASS_MISSILE1, 0x47, 0xC4, 0x10},
    {ACTOR_CLASS_WEAPON1, 0x48, 0xC3, 0x0},
    {0x0, 0x47, 0xF1, 0x20},
    {0x0, 0x47, 0xF2, 0x0},
};

static s32 s_ParticleJitter[16] = {
    0x2800, -0x1400, 0xC00,   0x1C00, -0x2C00, 0x400,  -0x1400, 0x2000,
    0x1400, -0x2000, -0x3000, 0x800,  0x2400,  -0x800, 0x1000,  0x800};

// Two particles of slot 6 that fade to black (PARTICLE_FADE_END), with a
// random red, z angle, size and launch.
static ParticleEmitter s_EndBurstEmitter = {
    {{{0x0, 0x64, 0x1},   {0x0, 0x0, 0x1},      {0x0, 0x0, 0x1},
      {-0x6, 0x0, 0x1},   {-0x8, 0x0, 0x1},     {0x0, 0x0, 0x1},
      {0x0, 0x0, 0x1},    {0x0, 0x0, 0x1},      {0x0, 0x0, 0x1},
      {0x0, 0x0, 0x1},    {0x0, 0x0, 0x1},      {0x0, 0x0, 0x1},
      {0x0, 0x0, 0x1},    {0xA000, 0x0, 0x1},   {0x0, 0x0, 0x1},
      {0x8, 0x0, 0x1},    {0x10, 0x0, 0x1},     {0x0, 0x0, 0x1},
      {0x0, 0x0, 0x1},    {-0x200, 0x400, 0x1}, {0x0, 0x0, 0x1},
      {0x0, 0x0, 0x1},    {0x0, 0x0, 0x1},      {0x100, 0x80, 0x1},
      {0x80, 0x0, 0x1},   {0x64, 0x5, 0x1},     {0x300, 0x100, 0x1},
      {0x0, 0x1000, 0x1}, {0x400, 0x0, 0x1},    {-0x400, 0x0, 0x1},
      {0x5, 0x0, 0x1},    {0x2, 0x0, 0x1}}},
    PARTICLE_FADE_END,
    6,
    -1,
    -1,
    0,
    0,
    {0, 0},
    -0x765FE3,
    0xE880001,
    0x0};

// The ROM reaches these small strings through lui/%lo, not $gp: an extern
// with no size before each definition reproduces that.
extern char g_HexFormat[];
extern char g_DecimalFormat[];
char g_HexFormat[] = "$%08lX";
char g_DecimalFormat[] = "%ld";

static void (*s_ParticleUpdates[12])(Particle*) = {
    NULL,
    ParticleUpdateGrow,
    ParticleUpdateFlameToSmoke,
    ParticleUpdateFadeOut,
    ParticleUpdateDriftThenBurst,
    ParticleUpdateCycleColor,
    ParticleUpdatePuffOnEnd,
    ParticleUpdateFlicker,
    ParticleUpdateBounce,
    ParticleUpdateBounceBurst,
    ParticleUpdateBurstOnEnd,
    ParticleUpdateEmitOnEnd};

// The names of the parameters EMIT_R to EMIT_REF, for EmitterFieldSet's dump,
// which prints nothing in this build. The tables come before the Rig's
// functions because GCC emits an initializer's strings where the table is
// defined, and the ROM has the long ones before RigBeamStateUpdate's jump
// table.
static char* s_ParticleParamNames[EMIT_UPDATE] = {
    "R",         "G",          "B",          "RFADE",    "GFADE",
    "BFADE",     "X",          "Y",          "Z",        "VX",
    "VY",        "VZ",         "AX",         "AY",       "AZ",
    "SCALE_ADJ", "LIFESPAN",   "ROTX",       "ROTY",     "ROTZ",
    "ROTINCX",   "ROTINCY",    "ROTINCZ",    "SCALE",    "ANIMSPEED",
    "LAUNCHVEL", "LAUNCHXROT", "LAUNCHZROT", "CONEXROT", "CONEZROT",
    "CONESIZE",  "NUM",        "FLAGS",      "ANIM",     "PART",
    "REF"};

// LevelLoad and LevelLoadingScreen call it right after EntityPoolInit
// rebuilds the entity pool: these would point into the old one.
void EntityPointersClear(void) {
    g_RigHeldActor = NULL;
    g_CameraFocusEntity = NULL;
    g_PlayerEntity = NULL;
    g_PlayerData = NULL;
}

// The measure of SignedDist2d (solid.c), from the state's position to `pos`
// along the state's angle: negative when `pos` is behind.
s32 PathSignedDistance(PathState* state, s32* pos) {
    s32 dx = pos[0] - state->x;
    s32 dz = pos[2] - state->z;
    s32 dist = ApproxDist2d(dx, dz);
    s32 sc = g_SinCosTable[state->angle & 0xFFF];

    dx >>= 12;
    dz >>= 12;
    if (dx * -(sc >> 16) + dz * -(s16)sc < 0) {
        dist = -dist;
    }
    return dist;
}

// The natives of the Rig's grabber keep their state in its thread's registers
// (RIG_REG_*). The grabber's script sets the first stage, not this.
void RigBeamStateInit(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    EntityData* holder;
    s32 aim;

    data->unk160[RIG_VAR_SWING_MAX] = 1;
    data->unk160[RIG_VAR_SWING_ACCEL] = 1;
    g_RigHeldActor = NULL;
    data->unk160[RIG_VAR_SWING] = 0;
    data->props.rot[0].flags |= ROT_ACTIVE;
    holder = data->parent->data;
    holder->unk160[WEX_VAR_RIG_MOVE] = 0;
    data->target.entity = holder->target.entity;
    PathStateCopy(&holder->pathState, &data->pathState);
    data->beamTrail = BeamTrailAlloc(&data->pathState.x);
    if (data->beamTrail == NULL) {
        data->flags.half[0] |= ENTITY_REMOVE;
        return;
    }
    if (holder->props.facing == -1) {
        aim = s_RigAimFacingLeft[g_Pads[0].buttons & BUTTON_DPAD];
    } else {
        aim = s_RigAimFacingRight[g_Pads[0].buttons & BUTTON_DPAD];
    }
    data->unk160[RIG_VAR_SWING_AIM] = aim;
    ctx->regs[RIG_REG_ANGLE] = aim;
    ctx->regs[RIG_REG_BRIGHTNESS] = 128;
    ctx->regs[RIG_REG_PAD] = 0;
    ctx->regs[RIG_REG_PAD_RELEASED] = 0;
    ctx->regs[RIG_REG_PAD_HELD] = 0;
    ctx->regs[RIG_REG_TURN_SPEED] = 0;
    ctx->regs[RIG_REG_WOBBLE] = 0;
    ctx->regs[RIG_REG_BRIGHTNESS_STEP] = 8;
}

// ClampAbs (physics.c) with its tests in the other order.
static inline s32 ClampTo(s32 value, s32 limit) {
    if (value < -limit) {
        return -limit;
    } else if (value > limit) {
        return limit;
    }
    return value;
}

static inline void SpeedToward(s32* speed, s32 pos, s32 target, s32 accel) {
    if (pos < target) {
        *speed += accel;
    } else {
        *speed -= accel;
    }
}

static inline void SpeedLimit(s32* speed, s32 maxSpeed) {
    if (*speed > maxSpeed) {
        *speed = maxSpeed;
    } else if (*speed < -maxSpeed) {
        *speed = -maxSpeed;
    }
}

static inline void BeamTrailPointPull(
    BeamTrailPoint* point, s32* target, s32 accel, s32 maxSpeed) {
    SpeedToward(&point->vel[0], point->pos[0], target[0], accel);
    SpeedToward(&point->vel[1], point->pos[1], target[1], accel);
    SpeedToward(&point->vel[2], point->pos[2], target[2], accel);
    SpeedLimit(&point->vel[0], maxSpeed);
    SpeedLimit(&point->vel[1], maxSpeed);
    SpeedLimit(&point->vel[2], maxSpeed);
}

// From now on the point moves freely: its speed turns from its path's axes to
// the world's.
static inline void BeamTrailPointRelease(BeamTrailPoint* point) {
    s32 lateralVel[3];
    s32 alongVel[3];

    if (!(point->flags & TRAIL_POINT_FREE)) {
        point->flags |= TRAIL_POINT_FREE;
        lateralVel[0] = 0;
        lateralVel[2] = point->vel[2];
        VectorRotateY(lateralVel, point->pathState.angle + 0x400);
        //! @bug Lacks the quarter turn given to lateralVel: the speed
        //! along the path ends up sideways to it.
        alongVel[0] = point->vel[0];
        alongVel[2] = 0;
        VectorRotateY(alongVel, point->pathState.angle);
        point->vel[0] = alongVel[0] + lateralVel[0];
        point->vel[2] = alongVel[2] + lateralVel[2];
    }
}

// Turns the beam toward the D-pad's aim.
static inline void RigBeamTurn(ScriptCtx* ctx, EntityData* holder) {
    s32 delta;
    // Not literals below: the registers change.
    s32 turn;
    s32 limit;

    if (ctx->regs[RIG_REG_STAGE] >= RIG_BEAM_FADING) {
        ctx->regs[RIG_REG_TURN_SPEED] = 0;
    }
    if (holder->props.facing == -1) {
        delta = s_RigAimFacingLeft[g_Pads[0].buttons & BUTTON_DPAD] -
                ctx->regs[RIG_REG_ANGLE];
    } else {
        delta = s_RigAimFacingRight[g_Pads[0].buttons & BUTTON_DPAD] -
                ctx->regs[RIG_REG_ANGLE];
    }
    turn = 0x100;
    limit = 0x40;
    delta = ClampTo(delta, turn);
    delta -= ctx->regs[RIG_REG_TURN_SPEED];
    delta = ClampTo(delta, limit);
    ctx->regs[RIG_REG_TURN_SPEED] += delta;
    ctx->regs[RIG_REG_ANGLE] += ctx->regs[RIG_REG_TURN_SPEED];
}

// Steps the beam's stage and brightness: a new beam is out at `level` and
// wavers around it, a fading one is gone once dark.
static inline void RigBeamStageUpdate(
    ScriptCtx* ctx, BeamTrail* trail, s32 level) {
    switch (ctx->regs[RIG_REG_STAGE]) {
    case RIG_BEAM_NEW:
        ctx->regs[RIG_REG_STAGE] = RIG_BEAM_OUT;
        ctx->regs[RIG_REG_BRIGHTNESS] = level;
        trail->heldAngle = BEAM_TRAIL_NOT_HELD;
        break;

    case RIG_BEAM_OUT:
    case RIG_BEAM_NO_GRAB:
        ctx->regs[RIG_REG_BRIGHTNESS] += ctx->regs[RIG_REG_BRIGHTNESS_STEP];
        if (ctx->regs[RIG_REG_BRIGHTNESS] < level - 32) {
            ctx->regs[RIG_REG_BRIGHTNESS] = level - 32;
            if (ctx->regs[RIG_REG_BRIGHTNESS_STEP] < 0) {
                ctx->regs[RIG_REG_BRIGHTNESS_STEP] =
                    -ctx->regs[RIG_REG_BRIGHTNESS_STEP];
            }
        } else if (ctx->regs[RIG_REG_BRIGHTNESS] > level + 32) {
            ctx->regs[RIG_REG_BRIGHTNESS] = level + 32;
            if (ctx->regs[RIG_REG_BRIGHTNESS_STEP] > 0) {
                ctx->regs[RIG_REG_BRIGHTNESS_STEP] =
                    -ctx->regs[RIG_REG_BRIGHTNESS_STEP];
            }
        }
        break;

    case RIG_BEAM_FADING:
    case RIG_BEAM_GONE:
        ctx->regs[RIG_REG_BRIGHTNESS] -= 16;
        if (ctx->regs[RIG_REG_BRIGHTNESS] < 0) {
            ctx->regs[RIG_REG_STAGE] = RIG_BEAM_GONE;
            ctx->regs[RIG_REG_BRIGHTNESS] = 0;
        }
        break;
    }
}

// Raises `limit` to |a - b| >> shift, in the function's goal, cur, d and tmp:
// with locals of its own the registers change.
#define RAISE_TO_DIFF(limit, a, b, shift)                                      \
    do {                                                                       \
        goal = (a);                                                            \
        cur = (b);                                                             \
        d = goal - cur;                                                        \
        if (d < 0) {                                                           \
            d = cur - goal;                                                    \
        }                                                                      \
        tmp = d >> (shift);                                                    \
        if (tmp > (limit)) {                                                   \
            (limit) = tmp;                                                     \
        }                                                                      \
    } while (0)

void RigBeamStateUpdate(ScriptCtx* ctx) {
    BeamTrailStart start;
    s32 target[3];
    Entity* ent;
    EntityData* data;
    BeamTrail* trail;
    EntityData* holder;
    Entity* heldEnt;
    EntityData* held;
    BeamTrailPoint* point;
    s32 i;
    s32 energy;
    s32 angle;
    // One scratch for the random table index and the scaled distances: the
    // ROM keeps both in one register.
    s32 tmp;
    s32 radius;
    s32 accel;
    s32 maxSpeed;
    s32 d;
    s32 goal;
    s32 cur;
    s32 sound;

    g_ScriptGlobals.vars.rigSparkTimer = 15;
    ent = ctx->entity;
    if (ent == NULL || (trail = (data = ent->data)->beamTrail) == NULL ||
        data->parent == NULL) {
        g_ErrorCount++;
        return;
    }
    holder = data->parent->data;
    for (i = 0; i < 8; i++) {
        if (holder->points[i].id == POINT_RIG_BEAM) {
            trail->origin[0] = holder->points[i].pos[0];
            trail->origin[1] = holder->points[i].pos[1];
            trail->origin[2] = holder->points[i].pos[2];
            break;
        }
    }
    if (g_ScriptGlobals.vars.rigRedBeam != 0) {
        trail->spriteSlot = SHEET_BEAM_RED;
    } else {
        trail->spriteSlot = SHEET_BEAM;
    }
    heldEnt = data->held;
    held = NULL;
    if (heldEnt != NULL) {
        held = heldEnt->data;
        start.pos[0] =
            heldEnt->matrix.t[0] - RngBelow(FIXED(held->props.width)) +
            (held->props.width << 11);
        start.pos[1] =
            heldEnt->matrix.t[1] - RngBelow(FIXED(held->props.height));
        start.pos[2] =
            heldEnt->matrix.t[2] - RngBelow(FIXED(held->props.width)) +
            (held->props.width << 11);
        if (g_ScriptGlobals.vars.rigRedBeam &&
            !(held->props.grabFlags & (GRAB_SWING | GRAB_NO_RED_BEAM))) {
            BeamTrailEmitSpark(trail, SHEET_EXPLOSION, 128, start.pos);
        } else {
            trail->spriteSlot = SHEET_BEAM;
            if (!(g_LogicFrameCount & 3)) {
                BeamTrailEmitSpark(trail, 6, 128, start.pos);
            }
        }
        if (held->props.grabFlags & GRAB_SWING) {
            energy = RigEnergyAdd(-1);
            trail->spriteSlot = SHEET_BEAM_CABLE;
        } else {
            PathStateCopy(&holder->pathState, &data->pathState);
            energy = RigEnergyAdd(-2);
        }
        // Negative: PROPS_PLAYER_ON_TOP.
        if ((held->flags.half[0] & (ENTITY_DEAD | ENTITY_REMOVE)) ||
            (held->props.grabFlags & GRAB_IMMUNE) || held->props.flags < 0) {
            RigBeamReleaseHeld(ctx);
            heldEnt = NULL;
            held = NULL;
        }
    } else {
        holder->unk160[WEX_VAR_RIG_MOVE] = 1;
        PathStateCopy(&holder->pathState, &data->pathState);
        energy = RigEnergyAdd(-2);
    }
    if ((energy <= 0 || ctx->regs[RIG_REG_STAGE] >= RIG_BEAM_FADING) &&
        !(RngNext() & 3)) {
        start.pos[0] = trail->origin[0];
        start.pos[1] = trail->origin[1];
        start.pos[2] = trail->origin[2];
        SpawnSwirl(start.pos, 0x32, 0x80);
        if (energy <= 0 && !(g_LogicFrameCount & 3)) {
            sound = SfxVolumeFromEntity(ctx);
            SfxPlayVoice(
                SOUND_RIG_NO_ENERGY, sound, SfxPanFromEntity(&data->mainThread),
                SFX_NOT_POSITIONAL);
        }
    }
    if (energy <= 0 && ctx->regs[RIG_REG_STAGE] < RIG_BEAM_FADING) {
        ctx->regs[RIG_REG_STAGE] = RIG_BEAM_FADING;
    }
    RigBeamTurn(ctx, holder);
    angle = (RngNext() & 0xFF) - 0x80;
    angle += ctx->regs[RIG_REG_ANGLE];
    angle &= 0xFFF;
    radius = data->props.moveSpeed;
    radius >>= 12;
    radius += RngNext() & 0x3F;
    start.vel[0] = (SINE(angle) * radius) >> 12;
    start.vel[1] = -((s16)g_SinCosTable[angle] * radius) >> 12;
    start.vel[2] = RngRange(-0x20, 0x20);
    start.pos[0] = trail->origin[0];
    start.pos[1] = trail->origin[1];
    start.pos[2] = trail->origin[2];
    start.halfWidth[0] = start.vel[1] << 11;
    start.halfWidth[1] = start.vel[0] << 11;
    start.halfWidth[2] = FIXED(RngRange(-0x10, 0x10));
    start.vel[0] <<= 12;
    start.vel[1] <<= 12;
    start.vel[2] <<= 12;
    BeamTrailStepAndEmit(trail, &start);
    energy = (energy >> 3) + 64;
    RigBeamStageUpdate(ctx, trail, energy);
    if (ctx->regs[RIG_REG_STAGE] < RIG_BEAM_GONE) {
        BeamTrailDraw(trail, ctx->regs[RIG_REG_BRIGHTNESS]);
        data->pauseDraw = BeamTrailPauseDraw;
        RigBeamAddCollisionBoxes(ctx);
    }
    // The trail's free points (TRAIL_POINT_FREE) follow no carried actor's
    // motion (BeamTrailStepAndEmit) unless RigCarrySpring sets it below.
    trail->heldAngle = BEAM_TRAIL_NOT_HELD;
    if (ctx->regs[RIG_REG_STAGE] >= RIG_BEAM_FADING || held == NULL) {
        return;
    }
    if (held->props.grabFlags & GRAB_SWING) {
        RigSwingCableUpdate(ctx, ent, heldEnt);
    } else {
        RigCarrySpring(ctx);
    }
    if (g_ScriptGlobals.vars.rigCableDist > 0x1770000 &&
        ctx->regs[RIG_REG_STAGE] < RIG_BEAM_GONE) {
        ctx->regs[RIG_REG_STAGE] = RIG_BEAM_FADING;
    }
    accel = 0x28000;
    target[0] = held->props.anchor[0];
    maxSpeed = 0xC8000;
    target[1] = held->props.anchor[1];
    target[2] = held->props.anchor[2];
    for (i = 0; i < trail->count; i++) {
        point = &trail->points[(trail->first + trail->count - i) &
                               (BEAM_TRAIL_SIZE - 1)];
        BeamTrailPointRelease(point);
        if (i == 12) {
            point->pos[0] = target[0];
            point->pos[1] = target[1];
            point->pos[2] = target[2];
            accel = 0;
            maxSpeed = 0;
        } else if (i == 13) {
            tmp = (RngNext() << 6) & 0xFC0;
            point->vel[0] = SINE(tmp) * 400;
            radius = ((s16)g_SinCosTable[tmp] * 25) >> 8;
            tmp = (RngNext() << 6) & 0xFC0;
            point->vel[1] = radius * SINE(tmp);
            point->vel[2] = radius * (s16)g_SinCosTable[tmp];
            point->pos[0] = target[0];
            point->pos[1] = target[1];
            point->pos[2] = target[2];
            maxSpeed = 0x3E8000;
        } else if (i >= 14) {
            accel = 0x28000;
        } else if (i >= 8) {
            accel = 0xC8000;
            RAISE_TO_DIFF(accel, target[0], point->pos[0], 1);
            RAISE_TO_DIFF(accel, target[1], point->pos[1], 1);
            RAISE_TO_DIFF(accel, target[2], point->pos[2], 1);
            maxSpeed = 0x190000;
            RAISE_TO_DIFF(maxSpeed, target[0], point->pos[0], 2);
            RAISE_TO_DIFF(maxSpeed, target[1], point->pos[1], 2);
            RAISE_TO_DIFF(maxSpeed, target[2], point->pos[2], 2);
        } else {
            accel += 0x14000;
            maxSpeed += 0x1E000;
        }
        BeamTrailPointPull(point, target, accel, maxSpeed);
    }
}

// Every second point behind the newest, over at most 18 points, gets an
// attack box, except those stopped at a GRAB_STOPS_BEAM entity
// (TRAIL_POINT_STOPPED). Each box carries its point's slot for
// RigBeamOnHitGrab.
void RigBeamAddCollisionBoxes(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    BeamTrail* trail = data->beamTrail;
    KxpsBox shape;
    s32 origin[3];
    s32 count;
    s32 index;
    s32 slot;
    s32 n;

    origin[0] = trail->origin[0];
    origin[1] = trail->origin[1];
    origin[2] = trail->origin[2];
    shape.type = BOX_ATTACK;
    shape.id = 100;
    shape.halfX = 300;
    shape.halfY = 300;
    shape.halfZ = 300;
    count = trail->count;
    if (count < 2) {
        return;
    }
    index = trail->first;
    if (count >= 19) {
        index += count - 18;
        count = 18;
    }
    index += count & 1;
    for (n = count & ~1; n > 0; n -= 2, index += 2) {
        BeamTrailPoint* point;
        CollisionBox* box;

        slot = index & (BEAM_TRAIL_SIZE - 1);
        point = &trail->points[slot];
        if (point->flags & TRAIL_POINT_STOPPED) {
            continue;
        }
        shape.centerX.half = (point->pos[0] - origin[0]) >> 12;
        shape.centerY.half = (point->pos[1] - origin[1]) >> 12;
        shape.centerZ.half = (point->pos[2] - origin[2]) >> 12;
        box = CollisionBoxAdd(data, origin, &shape);
        if (box != NULL) {
            box->id = slot;
        }
    }
}

// A fast swing shakes the camera and deals 200 (0 with vars.walking over 8, but
// the scripts only store 0 and 1 in it).
static inline void RigCarryImpact(
    Entity* heldEnt, EntityData* held, s32 speed) {
    s32 n;

    n = ABS(speed) >> 1;
    if (n > 30) {
        if (n > 200) {
            n = 200;
        }
        CameraShakeRequest(&heldEnt->matrix.t[0], -n * 2, 0);
        held->props.flags |= PROPS_RIG_IMPACT;
        n = 200;
        if (g_ScriptGlobals.vars.walking > 8) {
            n = 0;
        }
        if (EntityApplyDamage(held, -n) == 0) {
            PadRumbleSmall(0, 8, 0xFF);
            PadRumbleBig(0, 0xF, 0x96);
            for (n = held->dropCount; n != 0; n--) {
                ActorCreateAtParent(
                    heldEnt, ACTOR_CLASS_EXTRA_LIFE, EXTRA_LIFE_ENERGY);
            }
        } else {
            PadRumbleSmall(0, 8, 0xA0);
            PadRumbleBig(0, 0xF, 0x82);
        }
    }
}

// A contact new this frame (ground, a solid, an end of the path, or another
// entity: PROPS_RIG_CONTACT) reverses the swing at half speed. Resting on the
// ground or a solid stops one over 32.
static inline void RigCarryContact(
    EntityData* data, Entity* heldEnt, EntityData* held) {
    if (((held->props.flags & (PROPS_ON_GROUND | PROPS_ON_SOLID)) &&
         !(held->props.prevFlags & (PROPS_ON_GROUND | PROPS_ON_SOLID))) ||
        ((held->pathState.flags.word &
          (PATH_STATE_AT_START << 16 | PATH_STATE_AT_START)) ==
         PATH_STATE_AT_START) ||
        ((held->pathState.flags.half[0] & PATH_STATE_AT_END) &&
         !(held->pathState.flags.half[1] & PATH_STATE_AT_END)) ||
        ((held->props.flags & PROPS_RIG_CONTACT) &&
         !(held->props.prevFlags & PROPS_RIG_CONTACT))) {
        RigCarryImpact(heldEnt, held, data->unk160[RIG_VAR_SWING]);
        data->unk160[RIG_VAR_SWING] =
            (data->unk160[RIG_VAR_SWING] >> 1) - data->unk160[RIG_VAR_SWING];
    } else if (held->props.flags & (PROPS_ON_GROUND | PROPS_ON_SOLID)) {
        if (ABS(data->unk160[RIG_VAR_SWING]) > 32) {
            data->unk160[RIG_VAR_SWING] = 0;
        }
    }
}

// Half of the way, up to 250, to the 3000 to 3250 units from Wex the actor is
// kept at: positive outwards.
static inline s32 RigCarryPush(void) {
    s32 d;
    s32 push;

    d = g_ScriptGlobals.vars.rigCableDist >> 12;
    push = 0;
    if (d < 3000) {
        push = (3000 - d) >> 1;
    } else if (g_ScriptGlobals.vars.rigCableDist > 0xCB2000) {
        push = (0xCB2 - d) >> 1;
    }
    if (push > 250) {
        push = 250;
    }
    if (push < -250) {
        push = -250;
    }

    return push;
}

// RIG_VAR_SWING_AIM is the D-pad's or, once released, the angle the actor had
// then. Also sets how fast the swing may go and change, and damps it.
static inline void RigSwingAim(
    ScriptCtx* ctx, EntityData* data, EntityData* holder, s32 angle) {
    s32 pad;
    s32 prev;

    pad = g_Pads[0].buttons;
    if (pad & BUTTON_DPAD) {
        prev = ctx->regs[RIG_REG_PAD] & BUTTON_DPAD;
        if (prev & pad) {
            if (ctx->regs[RIG_REG_PAD] != (pad & BUTTON_DPAD)) {
                ctx->regs[RIG_REG_PAD_HELD] = 0;
                ctx->regs[RIG_REG_PAD_RELEASED] = 0;
            } else if (++ctx->regs[RIG_REG_PAD_HELD] >= 16) {
                if (ctx->regs[RIG_REG_PAD] == BUTTON_LEFT ||
                    ctx->regs[RIG_REG_PAD] == BUTTON_RIGHT) {
                    holder->unk160[WEX_VAR_RIG_MOVE] = 1;
                }
            }
        } else {
            ctx->regs[RIG_REG_PAD_HELD] = 0;
            holder->unk160[WEX_VAR_RIG_MOVE] = 0;
            if (ctx->regs[RIG_REG_PAD_RELEASED] >= 2) {
                if (angle <= 0 && (g_Pads[0].buttons & BUTTON_LEFT)) {
                    holder->unk160[WEX_VAR_RIG_MOVE] = 1;
                }
                if (angle >= 0 && (g_Pads[0].buttons & BUTTON_RIGHT)) {
                    holder->unk160[WEX_VAR_RIG_MOVE] = 1;
                }
            }
        }
        ctx->regs[RIG_REG_PAD] = g_Pads[0].buttons & BUTTON_DPAD;
        data->unk160[RIG_VAR_SWING_MAX] = 0x200;
        data->unk160[RIG_VAR_SWING_ACCEL] = 0x40;
        if (holder->unk160[WEX_VAR_RIG_MOVE] == 0) {
            if (holder->props.facing == -1) {
                data->unk160[RIG_VAR_SWING_AIM] =
                    s_RigAimFacingLeft[g_Pads[0].buttons & BUTTON_DPAD];
            } else {
                data->unk160[RIG_VAR_SWING_AIM] =
                    s_RigAimFacingRight[g_Pads[0].buttons & BUTTON_DPAD];
            }
            if (ctx->regs[RIG_REG_PAD_RELEASED] >= 3 &&
                ctx->regs[RIG_REG_PAD_HELD] < 8) {
                data->unk160[RIG_VAR_SWING_MAX] = 0x100;
                data->unk160[RIG_VAR_SWING_ACCEL] = 0x20;
            }
        }
        if (ctx->regs[RIG_REG_PAD_HELD] >= 21) {
            data->unk160[RIG_VAR_SWING_MAX] = 0x100;
            data->unk160[RIG_VAR_SWING_ACCEL] = 0x20;
            data->unk160[RIG_VAR_SWING] =
                (data->unk160[RIG_VAR_SWING] * 0xED4) >> 12;
        }
    } else {
        holder->unk160[WEX_VAR_RIG_MOVE] = 0;
        data->unk160[RIG_VAR_SWING_MAX] = 0x100;
        data->unk160[RIG_VAR_SWING_ACCEL] = 0x20;
        if (ctx->regs[RIG_REG_PAD] != 0) {
            data->unk160[RIG_VAR_SWING_AIM] = angle;
            ctx->regs[RIG_REG_PAD] = 0;
            ctx->regs[RIG_REG_PAD_RELEASED] = 0;
        } else {
            ctx->regs[RIG_REG_PAD_RELEASED]++;
        }
        data->unk160[RIG_VAR_SWING] =
            (data->unk160[RIG_VAR_SWING] * 0xF38) >> 12;
    }
}

// What the actor does not take of the swing, out of 0x100: all with
// GRAB_NO_CARRY, or with GRAB_CARRY_RED_ONLY unless the beam is red; least on
// the red beam without GRAB_NO_RED_BEAM.
static inline s32 RigSwingLoss(EntityData* held) {
    if ((held->props.grabFlags & GRAB_NO_CARRY) ||
        ((held->props.grabFlags & GRAB_CARRY_RED_ONLY) &&
         g_ScriptGlobals.vars.rigRedBeam == 0)) {
        return 0x100;
    }
    if (g_ScriptGlobals.vars.rigRedBeam == 0 ||
        (held->props.grabFlags & GRAB_NO_RED_BEAM)) {
        return 0x96;
    }
    return 0x80;
}

// `speed` on each axis, 0 into what the actor already touches.
static inline void RigCarrySpeedSet(EntityData* held, s32* speed) {
    if ((speed[0] < 0 && (held->props.flags & PROPS_CONTACT_BEHIND)) ||
        (speed[0] > 0 && (held->props.flags & PROPS_CONTACT_AHEAD))) {
        held->props.velocity[0].speed = 0;
        held->props.velocity[0].targetSpeed = 0;
    } else {
        held->props.velocity[0].targetSpeed = held->props.velocity[0].speed =
            speed[0];
    }
    if ((speed[1] < 0 && (held->props.flags & PROPS_CONTACT_ABOVE)) ||
        (speed[1] > 0 && (held->props.flags & PROPS_CONTACT_BELOW))) {
        held->props.velocity[1].speed = 0;
        held->props.velocity[1].targetSpeed = 0;
    } else {
        held->props.velocity[1].targetSpeed = held->props.velocity[1].speed =
            speed[1];
    }
}

// Swings the held actor around Wex toward the aim the D-pad gives and sets its
// velocity. It also pushes the actor toward 3000..3250 units from Wex (along
// his path, and from the height of the beam's origin), unless it is
// GRAB_NO_CARRY, or GRAB_CARRY_RED_ONLY while the beam is not red.
void RigCarrySpring(ScriptCtx* ctx) {
    s32 pos[4];
    s32 base[4];
    s32 delta[4];
    EntityData* data;
    Entity* heldEnt;
    EntityData* held;
    BeamTrail* trail;
    EntityData* holder;
    s32 v;
    s32 push;
    s32 angle;
    s32 aim;
    s32 k;
    s32 m;
    s32 r1;
    s32 r2;
    s32 t;
    s32 sine;
    s32 cosine;
    u16 grab;

    data = ctx->entity->data;
    heldEnt = data->held;
    held = heldEnt->data;
    trail = data->beamTrail;
    holder = data->parent->data;
    if (held->props.flags & PROPS_NO_PUSH) {
        RigBeamReleaseHeld(ctx);
        return;
    }
    RigCarryContact(data, heldEnt, held);
    base[0] = PathSignedDistance(&holder->pathState, held->props.anchor);
    base[1] = held->props.anchor[1] - trail->origin[1];
    g_ScriptGlobals.vars.rigCableDist = ApproxDist2d(base[0], base[1]);
    pos[0] = base[0];
    pos[1] = base[1];
    angle = -Atan2(base[0] >> 9, base[1] >> 9) + 0x800;
    grab = held->props.grabFlags;
    if (!(grab & GRAB_NO_CARRY) && (g_ScriptGlobals.vars.rigRedBeam != 0 ||
                                    !(grab & GRAB_CARRY_RED_ONLY))) {
        push = RigCarryPush();
        if (push != 0) {
            t = g_SinCosTable[angle & 0xFFF];
            sine = t >> 16;
            cosine = (s16)t;
            delta[0] = push * sine;
            delta[1] = push * cosine;
            if ((delta[0] < 0 &&
                 (held->pathState.flags.half[0] & PATH_STATE_AT_START)) ||
                (delta[0] > 0 &&
                 (held->pathState.flags.half[0] & PATH_STATE_AT_END))) {
                delta[1] = 0;
            }
            if (delta[1] < 0 && (held->props.flags & PROPS_CEILING)) {
                delta[0] = 0;
            }
            pos[0] += delta[0];
            pos[1] -= delta[1];
        }
    }
    RigSwingAim(ctx, data, holder, angle);
    aim = data->unk160[RIG_VAR_SWING_AIM];
    ctx->regs[RIG_REG_WOBBLE] += 0x100;
    aim += g_SinCosTable[ctx->regs[RIG_REG_WOBBLE] & 0xFFF] >> 24;
    k = RigSwingLoss(held);
    m = 0x100 - k;
    r1 = (data->unk160[RIG_VAR_SWING_MAX] * m) >> 8;
    r2 = (data->unk160[RIG_VAR_SWING_ACCEL] * m) >> 8;
    data->unk160[RIG_VAR_HELD_ANGLE] = angle;
    v = angle;
    if (v < 0) {
        v = -v;
    }
    angle = aim - angle;
    if (v > 0x51C) {
        angle &= 0xFFF;
        if (angle > 0x800) {
            angle -= 0x1000;
        }
    }
    angle = ClampTo(angle, r1);
    angle -= data->unk160[RIG_VAR_SWING];
    angle = ClampTo(angle, r2);
    data->unk160[RIG_VAR_SWING] += angle;
    t = g_SinCosTable[data->unk160[RIG_VAR_SWING] & 0xFFF];
    sine = t >> 16;
    cosine = (s16)t;
    delta[0] = FixedMulShift(pos[0], cosine, 12) -
               FixedMulShift(pos[1], sine, 12) - base[0];
    delta[1] = FixedMulShift(pos[0], sine, 12) +
               FixedMulShift(pos[1], cosine, 12) - base[1];
    RigCarrySpeedSet(held, delta);
    trail->heldSpeed = held->props.velocity[0].speed;
    trail->heldSpeedY = held->props.velocity[1].speed;
    trail->heldAngle = held->pathState.angle & 0xFFF;
}

// While the held actor is a GRAB_SWING one, Wex hangs from it on the beam:
// the D-pad's up and down set the cable's target length (g_RigCableTarget,
// which rigCableDist follows), left and right swing it, and Wex moves to the
// cable's end.
void RigSwingCableUpdate(ScriptCtx* ctx, Entity* grabber, Entity* heldEnt) {
    s32 base[3];
    EntityData* data = grabber->data;
    EntityData* held = heldEnt->data;
    EntityData* holder = data->parent->data;
    s32 value;
    s32 delta;

    // The else-if hangs from the whole test: with both held, up and down
    // cancel unless up reaches the clamp.
    if ((g_Pads[0].buttons & BUTTON_UP) &&
        (g_RigCableTarget -= 0x64000) < 0x7D0000) {
        g_RigCableTarget = 0x7D0000;
    } else if ((g_Pads[0].buttons & BUTTON_DOWN) &&
               (g_RigCableTarget += 0x64000) > 0xFA0000) {
        g_RigCableTarget = 0xFA0000;
    }
    if (g_ScriptGlobals.vars.rigCableDist > g_RigCableTarget &&
        (g_ScriptGlobals.vars.rigCableDist -= 0x96000) < g_RigCableTarget) {
        g_ScriptGlobals.vars.rigCableDist = g_RigCableTarget;
    } else if (
        g_ScriptGlobals.vars.rigCableDist < g_RigCableTarget &&
        (g_ScriptGlobals.vars.rigCableDist += 0x96000) > g_RigCableTarget) {
        g_ScriptGlobals.vars.rigCableDist = g_RigCableTarget;
    }
    base[0] = -FixedMulShift(
        g_ScriptGlobals.vars.rigCableDist,
        g_SinCosTable[data->props.rot[0].angle & 0xFFF] >> 16, 12);
    base[1] =
        FixedMulShift(g_ScriptGlobals.vars.rigCableDist,
                      (s16)g_SinCosTable[data->props.rot[0].angle & 0xFFF], 12);
    base[0] -= PathSignedDistance(&held->pathState, &data->pathState.x);
    base[1] = held->pathState.y + base[1] - data->pathState.y;
    PathMove(&data->pathState, base[0], data->props.width);
    data->pathState.y += base[1];
    if (data->pathState.y >= data->pathState.groundY) {
        data->pathState.y = data->pathState.groundY;
    }
    if (g_Pads[0].buttons & BUTTON_RIGHT) {
        data->props.rot[0].speed -= 8;
    } else if (g_Pads[0].buttons & BUTTON_LEFT) {
        data->props.rot[0].speed += 8;
    }
    if (data->props.rot[0].speed < 0) {
        holder->unk160[WEX_VAR_RIG_MOVE] = 1;
    } else if (data->props.rot[0].speed > 0) {
        holder->unk160[WEX_VAR_RIG_MOVE] = -1;
    } else if (data->props.rot[0].angle == data->props.rot[0].target) {
        holder->unk160[WEX_VAR_RIG_MOVE] = 0;
    }
    if (holder->props.state != WEX_STATE_SWING &&
        holder->props.state != WEX_STATE_SWING_START) {
        holder->props.state = WEX_STATE_SWING_START;
        SfxPlayVoice(SOUND_RIG_SWING, SFX_VOLUME_FULL,
                     SfxPanFromEntity(&holder->mainThread), SFX_NOT_POSITIONAL);
    }
    value = PathSignedDistance(&holder->pathState, &data->pathState.x);
    holder->props.velocity[0].speed = value;
    holder->props.velocity[0].targetSpeed = value;
    delta = data->pathState.y - holder->pathState.y;
    holder->props.velocity[2].speed = 0;
    holder->props.velocity[2].targetSpeed = 0;
    holder->props.velocity[0].speedAdd = 0;
    holder->props.velocity[1].speedAdd = 0;
    holder->props.velocity[2].speedAdd = 0;
    holder->props.velocity[0].moveAdd = 0;
    holder->props.velocity[1].moveAdd = 0;
    holder->props.velocity[2].moveAdd = 0;
    holder->props.fallDistance = 0;
    holder->props.velocity[1].speed = delta;
    holder->props.velocity[1].targetSpeed = delta;
    holder->props.flags &= ~(PROPS_DRIVE_X | PROPS_DRIVE_Y);
}

// The native of the grabber's BOX_ATTACK event (a box of its beam met another
// entity's); it does nothing while the beam holds an actor. The beam's point
// stops at a GRAB_STOPS_BEAM entity. Otherwise, before RIG_BEAM_NO_GRAB, it
// grabs the entity unless it is immune, dead or leaving, or Wex stands on it
// (PROPS_PLAYER_ON_TOP).
void RigBeamOnHitGrab(ScriptCtx* ctx) {
    s32 base[3];
    EntityData* data = ctx->entity->data;
    BeamTrail* trail = data->beamTrail;
    Entity* contact = data->contact;
    EntityData* other = contact->data;
    EntityData* holder;
    BeamTrailPoint* point;

    if (data->held != NULL) {
        return;
    }
    if (other->props.grabFlags & GRAB_STOPS_BEAM) {
        point = &trail->points[data->contactBox->id];
        point->flags |= TRAIL_POINT_STOPPED;
        point->vel[0] = 0;
        point->vel[1] = 0;
        point->vel[2] = 0;
        return;
    }
    if (ctx->regs[RIG_REG_STAGE] < RIG_BEAM_NO_GRAB &&
        !(other->props.grabFlags & GRAB_IMMUNE) && other->props.flags >= 0 &&
        !(other->flags.half[0] & (ENTITY_DEAD | ENTITY_REMOVE))) {
        data->held = contact;
        other->props.flags |= PROPS_HELD;
        other->flags.half[0] |= ENTITY_HELD;
        data->unk160[RIG_VAR_SWING] = 0;
        holder = data->parent->data;
        g_RigHeldActor = contact;
        base[0] = PathSignedDistance(&holder->pathState, &other->pathState.x);
        base[1] = other->pathState.y - trail->origin[1];
        g_ScriptGlobals.vars.rigCableDist = ApproxDist2d(base[0], base[1]);
        holder->unk160[WEX_VAR_RIG_MOVE] = 0;
        data->props.rot[0].accel = 0x11;
        data->props.rot[0].maxSpeed = 0x93;
        data->props.rot[0].target = 0;
        data->props.rot[0].speed = 0;
        data->props.rot[0].damping = 0xF5C;
        data->props.rot[0].flags =
            (data->props.rot[0].flags | ROT_PENDULUM | ROT_CAMERA_ROLL) &
            ~ROT_SPIN;
        g_RigCableTarget = 0xBB8000;
        data->props.rot[0].angle = -Atan2(base[0], base[1]) + 0x800;
    }
}

// An actor that is not a GRAB_SWING one keeps a quarter of its x and y speed.
// Either way Wex leaves the swing.
void RigBeamReleaseHeld(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    EntityData* holder = data->parent->data;
    EntityData* held;

    if (data->held == NULL) {
        return;
    }
    g_RigHeldActor = NULL;
    held = data->held->data;
    held->props.flags &= ~PROPS_HELD;
    held->flags.half[0] &= ~ENTITY_HELD;
    data->held = NULL;
    if (!(held->props.grabFlags & GRAB_SWING)) {
        held->props.velocity[0].targetSpeed >>= 2;
        held->props.velocity[0].speed >>= 2;
        held->props.velocity[1].targetSpeed >>= 2;
        held->props.velocity[1].speed >>= 2;
    }
    if (holder->props.state == WEX_STATE_SWING ||
        holder->props.state == WEX_STATE_SWING_START) {
        holder->props.state = WEX_STATE_JUMP;
    }
}

// Whether `other`, falling, reaches the top at height `pos` this tick, or
// already stood on a solid. The u8 result keeps the registers: an s32 one is
// merged with `hit`.
static inline u8 TiltContactLands(
    EntityData* other, s32 pos, s32 limit, s32 bottom) {
    s32 hit = 0;

    if (other->props.velocity[1].speed > 0) {
        if (pos >= limit && other->pathState.y >= pos && pos >= bottom) {
            hit = 1;
        } else if (other->props.prevFlags & PROPS_ON_SOLID) {
            hit = 1;
        }
        if (other->pathState.y - other->props.velocity[1].motion < pos &&
            other->pathState.y >= pos) {
            hit = 1;
        }
    }
    return hit;
}

// Native 0: the owner, a platform, tilts about z (props.rot[2]) toward where
// its contact stands on it, pushed by the contact's landing, and carries the
// contact on its tilted top; one that comes from below is held under it.
// NativeTiltSettle levels it again.
void NativeTiltOnContact(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    s32 pos = data->pathState.y;
    s16 angle = data->props.rot[2].angle + 0x400;
    s32 sc = g_SinCosTable[angle & 0xFFF];
    s32 sin = sc >> 16;
    s32 cos = (s16)sc;
    EntityData* other = data->contact->data;
    s32 dist =
        PathStateMeasure(&data->pathState, &other->pathState, &data->target) >>
        12;
    s32 raised;
    s32 top;
    s32 bottom;
    s32 limit;
    s32 absDist;
    s32 width;
    CollisionBox* box;

    pos -= cos * dist;
    raised = pos + 0x1F4000;
    top = other->pathState.y - FIXED(other->props.height);
    bottom = other->pathState.y - (other->props.height << 11);
    limit = bottom - other->props.velocity[1].motion;
    absDist = dist;
    if (dist < 0) {
        absDist = -dist;
    }
    box = data->contactBox;
    width = (box->bounds.max[0] - box->bounds.min[0]) >> 13;
    width = width * sin >> 12;
    if (TiltContactLands(other, pos, limit, bottom)) {
        if (absDist < width) {
            data->props.rot[2].target = dist * 284 / width;
            other->props.slope = data->props.rot[2].angle;
            //! @bug `&=` where a test was meant (here and below): the contact
            //! loses its other prevFlags bits for the rest of the tick.
            other->props.prevFlags &= PROPS_ON_SOLID;
            if (other->props.prevFlags == 0) {
                if (dist < 0) {
                    data->props.rot[2].speed +=
                        -other->props.velocity[1].speed >> 18;
                } else {
                    data->props.rot[2].speed +=
                        other->props.velocity[1].speed >> 18;
                }
            }
            data->props.flags |= PROPS_CONTACT_ABOVE;
            other->pathState.y = pos;
            other->props.flags |= PROPS_CONTACT_BELOW | PROPS_ON_SOLID;
            other->props.velocity[1].speed =
                other->props.velocity[1].speed * other->props.bounce >> 8;
        }
    } else if (top < raised && raised < bottom) {
        other->props.flags |= PROPS_CONTACT_ABOVE;
        other->pathState.y = raised + FIXED(other->props.height);
        if (other->pathState.groundY < other->pathState.y) {
            other->pathState.y = other->pathState.groundY;
            data->props.rot[2].speed = -data->props.rot[2].speed;
        } else {
            other->props.prevFlags &= PROPS_CONTACT_ABOVE;
            if (other->props.prevFlags == 0) {
                if (dist < 0) {
                    data->props.rot[2].speed +=
                        -other->props.velocity[1].speed >> 15;
                } else {
                    data->props.rot[2].speed +=
                        other->props.velocity[1].speed >> 15;
                }
            }
        }
        other->props.velocity[1].speed >>= 1;
    }
}

// Native 1: with nothing on it, the platform of NativeTiltOnContact springs
// back to level; it bounces off +-0x200 at half speed.
void NativeTiltSettle(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;

    if (!(data->props.flags & PROPS_CONTACT_ABOVE)) {
        data->props.rot[2].target = 0;
    }
    data->props.rot[2].flags |= ROT_CAMERA_ROLL;
    if (data->props.rot[2].angle < -0x200) {
        data->props.rot[2].angle = -0x200;
        data->props.rot[2].speed = -data->props.rot[2].speed >> 1;
    } else if (data->props.rot[2].angle > 0x200) {
        data->props.rot[2].angle = 0x200;
        data->props.rot[2].speed = -data->props.rot[2].speed >> 1;
    }
    data->props.rot[2].accel = 1;
    data->props.rot[2].maxSpeed = 0x20;
    data->props.rot[2].damping = 0xCCC;
    data->props.rot[2].flags &= ~ROT_SPIN;
}

// Native 6, the checkpoints' (class 30): Wex comes back to life at the
// owner's place on its path (script op 0x78, ScriptOpRespawnAtCheckpoint).
void NativeSaveCheckpoint(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    u8 path = data->pathState.pathIndex;
    s16 point = data->pathState.point;
    s16 step = data->pathState.step;

    g_CheckpointPath[0] = path;
    g_CheckpointPoint[0] = point;
    g_CheckpointStep[0] = step;
    ScriptGlobalsSave();
    SpawnPointsSave();
}

// Native 7: the owner is a flat solid for what touched it.
void NativeSolidFlat(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    EntityData* data = ent->data;

    EntitySolidFlat(ent, data->contact);
}

// Native 11: what touched the owner is a flat solid for it.
void NativeContactSolidFlat(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    EntityData* data = ent->data;

    EntitySolidFlat(data->contact, ent);
}

// Native 8: NativeSolidFlat while register 8 is 0 or 1; at 2 the owner and
// its contact (twice as fast) are thrown up, or off the slope with
// PROPS_SLOPE_PITCH. Any other value does nothing.
void NativeSolidFlatLaunch(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    EntityData* data = ent->data;
    EntityData* other = data->contact->data;
    s32 sc;
    s32 sine;
    s32 cosine;

    switch (ctx->regs[8]) {
    case 0:
    case 1:
        EntitySolidFlat(ent, data->contact);
        break;

    case 2:
        if (data->props.flags & PROPS_SLOPE_PITCH) {
            sc = g_SinCosTable[data->pathState.slope & 0xFFF];
            sine = sc >> 16;
            cosine = (s16)sc;
            data->props.velocity[0].speed += sine * 150;
            data->props.velocity[1].speed = -(cosine * 300);
            other->props.velocity[1].speed = -(cosine * 600);
            other->props.velocity[0].speed += sine * 400;
        } else {
            data->props.velocity[1].speed = -300 * 4096;
            other->props.velocity[1].speed = -600 * 4096;
        }
        break;
    }
}

// Native 9, the same as NativeSolidFlat.
void func_8002CC6C(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    EntityData* data = ent->data;

    EntitySolidFlat(ent, data->contact);
}

// Native 10: the owner is a solid with a rounded top for what touched it.
void NativeSolidDome(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    EntityData* data = ent->data;

    EntitySolidDome(ent, data->contact);
}

// Native 28, the same as NativeSolidDome.
void func_8002CCD4(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    EntityData* data = ent->data;

    EntitySolidDome(ent, data->contact);
}

// Native 12: the camera quakes at least as hard as register 4.
void NativeCameraQuake(ScriptCtx* ctx) {
    // Reading the global first keeps the ROM's load order.
    s32 current = g_QuakeStrength;
    s32 value = ctx->regs[4];

    if (current < value) {
        g_QuakeStrength = value;
    }
}

// Native 13, run by the rockets and spears where they hit: rumbles pad 0 by
// how near Wex is and how hard the owner hits (props.attack), and scatters
// register 4 particles of slot register 5.
void NativeImpactEffect(ScriptCtx* ctx) {
    s32 vel[3];
    VECTOR delta;
    Entity* ent = ctx->entity;
    EntityData* data = ent->data;
    Particle* node;
    s32 rumble;
    s32 count;
    s32 slot;
    s32 i;

    if (g_PlayerData == NULL) {
        rumble = 0x100;
    } else {
        delta.vx = (g_PlayerData->pathState.x - data->pathState.x) >> 12;
        delta.vy = (g_PlayerData->pathState.y - data->pathState.y) >> 12;
        delta.vz = (g_PlayerData->pathState.z - data->pathState.z) >> 12;
        rumble = ApproxDist3d(&delta);
        //! @bug No else: the near case's 0x100 then goes through the formula
        //! below as a distance (311), not as the full strength it is above.
        if (rumble < 1000) {
            rumble = 0x100;
        }
        if (rumble > 9000) {
            rumble = 0;
        } else {
            rumble = ((10000 - rumble) << 8) / 8000;
        }
    }
    rumble = rumble * data->props.attack / 333;
    if (rumble > 10) {
        if (rumble > 255) {
            rumble = 255;
        }
        PadRumbleSmall(0, 12, rumble);
        if (rumble > 200) {
            rumble = 200;
        }
        PadRumbleBig(0, 20, rumble);
    }
    count = ctx->regs[4];
    slot = ctx->regs[5];
    for (i = 0; i < count; i++) {
        vel[0] = FIXED(RngRange(-100, 100));
        vel[1] = (RngNext() & 0x7F000) - 0x40000;
        vel[2] = FIXED(RngRange(-100, 100));
        node = ParticleSpawn(slot, ent->matrix.t, vel, 0);
        if (node != NULL) {
            node->delay = RngNext() & 3;
            node->color.c.r = RngRange(0x40, 0x80);
            node->color.c.g = RngRange(0x40, 0x80);
            node->color.c.b = RngRange(0x40, 0x80);
            if (slot == SHEET_BURST) {
                node->color.c.b = node->color.c.r = node->color.c.g >> 2;
            }
            node->color.c.step[0] = 0;
            node->color.c.step[1] = 0;
            node->color.c.step[2] = 0;
            node->accelY = 0x4000;
            node->rotZ = RngNext();
            node->sprite->scale = RngRange(0x200, 0x280);
        }
    }
}

// Selects Wex's (`data`) weapon g_Weapons[index] if it has ammo, or with a
// negative index the first that has; WEAPON_POKKIT stays while vars.pokkitFlags
// is set.
void WeaponSelect(EntityData* data, s8 index) {
    Weapon* entry;
    s32 i;

    if (g_ScriptGlobals.vars.pokkitFlags == 0 ||
        data->unk160[WEX_VAR_WEAPON] != WEAPON_POKKIT) {
        if (index >= 0) {
            if (index < WEAPON_COUNT) {
                entry = &g_Weapons[index];
                if (g_ScriptGlobals.words[entry->ammoVar] != 0) {
                    data->unk160[WEX_VAR_WEAPON] = index;
                }
            }
        } else {
            for (i = 0; i < WEAPON_COUNT; i++) {
                if (g_ScriptGlobals.words[g_Weapons[i].ammoVar] != 0) {
                    data->unk160[WEX_VAR_WEAPON] = i;
                    break;
                }
            }
        }
    }
    g_ScriptGlobals.vars.weapon = data->unk160[WEX_VAR_WEAPON];
}

// Native 14.
void NativeWeaponSelect(ScriptCtx* ctx) {
    WeaponSelect(ctx->entity->data, ctx->regs[4]);
}

// Native 15, and Wex's fire button (RidePlayerUpdate): if the selected weapon
// has ammo, spawns its class at the owner (the new actor in g_SpawnedActor,
// NULL when none) and uses one, then selects another when it runs out. Register
// 4 says whether it fired.
void WeaponFire(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    EntityData* data = ent->data;
    Weapon* entry;
    s32* words;

    ctx->regs[4] = 0;
    entry = &g_Weapons[data->unk160[WEX_VAR_WEAPON]];
    words = g_ScriptGlobals.words;
    g_SpawnedActor = NULL;
    if (words[entry->ammoVar] == 0) {
        return;
    }
    g_SpawnedActor = ActorCreateAtParent(ent, entry->classId, 0);
    if (g_SpawnedActor == NULL) {
        return;
    }
    ctx->regs[4] = 1;
    g_ScriptGlobals.vars.firedWeapon = data->unk160[WEX_VAR_WEAPON];
    words[entry->ammoVar]--;
    if (words[entry->ammoVar] == 0) {
        WeaponSelect(data, WEAPON_ANY);
    }
}

// Native 16: on the ground or a solid the owner rolls: its slope (and the
// camera's roll) sets its speed along its facing, and it turns about x as a
// wheel of diameter props.height would (12867 is pi in 4.12).
void NativeRollDownSlope(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    s32 angle;
    s32 speed;
    s32 circumference;
    s32 spin;

    if (!(data->props.flags & (PROPS_ON_GROUND | PROPS_ON_SOLID))) {
        return;
    }
    if (data->props.flags & PROPS_ON_GROUND) {
        if (data->pathState.slope > 0x800) {
            angle = data->pathState.slope - 0x1000;
        } else {
            angle = data->pathState.slope;
        }
    } else {
        angle = 0;
    }
    speed = (angle * data->props.moveSpeed) >> 9;
    if (g_CameraData->roll != 0) {
        speed += FixedMulShift(g_CameraData->roll, data->props.moveSpeed, 7);
        data->props.flags |= PROPS_DRIVE_X;
        if (data->props.facing == 1) {
            data->props.velocity[0].targetSpeed = speed;
        } else {
            data->props.velocity[0].targetSpeed = -speed;
        }
    } else if (speed < -0x13FFF || speed > 0x13FFF) {
        data->props.flags |= PROPS_DRIVE_X;
        if (data->props.facing == 1) {
            data->props.velocity[0].targetSpeed = speed;
        } else {
            data->props.velocity[0].targetSpeed = -speed;
        }
    } else {
        data->props.flags &= ~PROPS_DRIVE_X;
    }
    circumference = (data->props.height * 12867) >> 12;
    spin = data->props.velocity[0].speed / circumference;
    data->props.rot[0].flags |= ROT_SPIN;
    data->props.rot[0].speed = spin;
    data->props.rot[0].target = spin;
    if (!(data->props.prevFlags & (PROPS_ON_GROUND | PROPS_ON_SOLID))) {
        data->props.rot[0].speed += RngNext() & 0x3F;
    }
}

// Native 17: points the owner at the middle of its target. One on a path
// turns props.rot[0] 0x5B a call toward it and moves at props.moveSpeed that
// way. Any other gets the pitch and yaw to it as the targets of props.rot[0]
// and rot[1] (RotAxisStep turns it there), and props.moveSpeed as its speed
// along the -z axis of the matrix built here from its current angles (whose
// translation is left 0 until EntityApplyMotion rewrites it).
void NativeAimAtTarget(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    EntityData* data = ent->data;
    Entity* target;
    EntityData* targetData;
    PathState* state;
    EntityProps* props;
    s16 heading;
    s32 diff;
    s16 angle;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 scale;
    s32 pitch;
    s32 yaw;
    s32 x;
    s32 y;

    data->props.facingAngle = 0;
    data->props.facingTarget = 0;
    if (data->target.entity == NULL) {
        return;
    }
    if (data->props.flags & PROPS_ON_PATH) {
        targetData = data->target.entity->data;
        state = &targetData->pathState;
        props = &targetData->props;
        if (targetData->generation != data->target.generation) {
            data->target.entity = NULL;
            return;
        }
        x = state->x;
        dx = (x - data->pathState.x) >> 12;
        y = state->y - (props->height << 11);
        dy = (y - data->pathState.y) >> 12;
        heading = -Atan2(dx, dy);
        diff = (data->props.rot[0].angle - heading) & 0xFFF;
        if (diff != 0) {
            if (diff > 0x800) {
                diff = 0x5B;
            } else {
                diff = -0x5B;
            }
        }
        angle = (data->props.rot[0].angle + diff) & 0xFFF;
        data->props.rot[0].angle = angle;
        data->props.velocity[0].targetSpeed = data->props.velocity[0].speed =
            FixedMulShift((s16)g_SinCosTable[angle], data->props.moveSpeed, 12);
        data->props.velocity[1].targetSpeed = data->props.velocity[1].speed =
            FixedMulShift(SINE(angle), data->props.moveSpeed, 12);
        return;
    }
    data->props.flags &= ~PROPS_BUILD_MATRIX;
    target = data->target.entity;
    data->props.facingAngle = 0;
    data->props.facingTarget = 0;
    targetData = target->data;
    x = target->matrix.t[0];
    dx = x - ent->matrix.t[0];
    dz = target->matrix.t[2] - ent->matrix.t[2];
    y = target->matrix.t[1] - (targetData->props.height << 11);
    dy = y - ent->matrix.t[1];
    pitch = ratan2(dy >> 12, ApproxDist2d(dx, dz) >> 12);
    yaw = ratan2(dx >> 12, dz >> 12);
    data->props.rot[0].target = ((pitch + 0x800) & 0xFFF) - 0x800;
    data->props.rot[1].target = ((yaw + 0x1000) & 0xFFF) - 0x800;
    data->props.rot[0].angle =
        ((data->props.rot[0].angle + 0x800) & 0xFFF) - 0x800;
    data->props.rot[1].angle =
        ((data->props.rot[1].angle + 0x800) & 0xFFF) - 0x800;
    ent->matrix.m[0][0] = data->props.axisScale[0] << 4;
    ent->matrix.m[1][0] = 0;
    ent->matrix.m[2][0] = 0;
    ent->matrix.m[0][1] = 0;
    ent->matrix.m[1][1] = data->props.axisScale[1] << 4;
    ent->matrix.m[2][1] = 0;
    ent->matrix.m[0][2] = 0;
    ent->matrix.m[1][2] = 0;
    ent->matrix.m[2][2] = data->props.axisScale[2] << 4;
    ent->matrix.pad = 0;
    ent->matrix.t[0] = 0;
    ent->matrix.t[1] = 0;
    ent->matrix.t[2] = 0;
    {
        s32 ang;
        s32 sc;
        s32 s;
        s32 c;
        s32 t;

        ang = data->props.rot[0].angle & 0xFFF;
        if (ang != 0) {
            sc = g_SinCosTable[ang];
            s = sc >> 16;
            c = (s16)sc;
            t = ent->matrix.m[1][0];
            ent->matrix.m[1][0] = (t * c - ent->matrix.m[2][0] * s) >> 12;
            ent->matrix.m[2][0] = (t * s + ent->matrix.m[2][0] * c) >> 12;
            t = ent->matrix.m[1][1];
            ent->matrix.m[1][1] = (t * c - ent->matrix.m[2][1] * s) >> 12;
            ent->matrix.m[2][1] = (t * s + ent->matrix.m[2][1] * c) >> 12;
            t = ent->matrix.m[1][2];
            ent->matrix.m[1][2] = (t * c - ent->matrix.m[2][2] * s) >> 12;
            ent->matrix.m[2][2] = (t * s + ent->matrix.m[2][2] * c) >> 12;
        }
    }
    {
        s32 ang;
        s32 sc;
        s32 s;
        s32 c;
        s32 t;

        ang = data->props.rot[1].angle & 0xFFF;
        if (ang != 0) {
            sc = g_SinCosTable[ang];
            s = sc >> 16;
            c = (s16)sc;
            t = ent->matrix.m[0][0];
            ent->matrix.m[0][0] = (t * c + ent->matrix.m[2][0] * s) >> 12;
            ent->matrix.m[2][0] = (ent->matrix.m[2][0] * c - t * s) >> 12;
            t = ent->matrix.m[0][1];
            ent->matrix.m[0][1] = (t * c + ent->matrix.m[2][1] * s) >> 12;
            ent->matrix.m[2][1] = (ent->matrix.m[2][1] * c - t * s) >> 12;
            t = ent->matrix.m[0][2];
            ent->matrix.m[0][2] = (t * c + ent->matrix.m[2][2] * s) >> 12;
            ent->matrix.m[2][2] = (ent->matrix.m[2][2] * c - t * s) >> 12;
        }
    }
    scale = (data->props.moveSpeed >> 4) / data->props.axisScale[0];
    data->props.velocity[0].targetSpeed = data->props.velocity[0].speed =
        -ent->matrix.m[0][2] * scale;
    data->props.velocity[1].targetSpeed = data->props.velocity[1].speed =
        -ent->matrix.m[1][2] * scale;
    data->props.velocity[2].targetSpeed = data->props.velocity[2].speed =
        -ent->matrix.m[2][2] * scale;
}

// Native 18: the entity register 5 picks (ScriptSelectEntity) takes the
// place of the one register 4 picks.
void NativeCopyTransform(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    Entity* first = ScriptSelectEntity(ent, ctx->regs[4]);
    Entity* second = ScriptSelectEntity(ent, ctx->regs[5]);

    if (first != NULL && second != NULL) {
        EntityCopyTransform(first, second, 0);
    }
}

// Native 37: the entity register 5 picks goes to the frame point of id
// register 6 of the one register 4 picks (moved along its path when it is on
// one), or to that entity when it has no such point.
//! @bug It reads both entities' data before testing them for NULL (a harmless
//! load from low RAM on the PlayStation), and on a path it sets the owner's
//! matrix y, not `second`'s: they differ when register 5 picks another entity.
void NativePlaceAtPoint(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    Entity* first = ScriptSelectEntity(ent, ctx->regs[4]);
    EntityData* data = first->data;
    Entity* second = ScriptSelectEntity(ent, ctx->regs[5]);
    EntityData* secondData = second->data;
    EntityPoint* spot;
    PathState* state;
    s32 kind;
    s32 dx;
    s32 dz;
    s32 dist;
    s32 angle;
    s32 value;
    s32 i;

    if (first == NULL || second == NULL) {
        return;
    }
    if (!(secondData->props.flags & PROPS_ON_PATH)) {
        second->matrix.t[0] = secondData->pathState.x = data->pathState.x;
        second->matrix.t[1] = secondData->pathState.y = data->pathState.y;
        second->matrix.t[2] = secondData->pathState.z = data->pathState.z;
    } else {
        EntityCopyTransform(first, second, 0);
    }
    spot = data->points;
    kind = ctx->regs[6];
    for (i = 0; i < data->boxCounts[BOX_POINTS]; i++, spot++) {
        if (spot->id == kind) {
            if (!(secondData->props.flags & PROPS_ON_PATH)) {
                second->matrix.t[0] = secondData->pathState.x = spot->pos[0];
                second->matrix.t[1] = secondData->pathState.y = spot->pos[1];
                second->matrix.t[2] = secondData->pathState.z = spot->pos[2];
                return;
            }
            state = &secondData->pathState;
            value = data->pathState.angle;
            dx = spot->pos[0] - state->x;
            dz = spot->pos[2] - state->z;
            dist = ApproxDist2d(dx, dz);
            angle = Atan2(dx, dz) - value;
            angle = ABS(angle);
            if (angle < 0x400) {
                dist = -dist;
            }
            PathMove(state, dist, 0);
            state->y = spot->pos[1];
            ent->matrix.t[1] = spot->pos[1];
            return;
        }
    }
}

// Native 50: the entity register 5 picks goes to the one register 4 picks,
// then along its path to the middle of that one's first box of list
// register 6 and kind register 7.
//! @bug It sets the owner's matrix y, not `second`'s, as NativePlaceAtPoint.
void NativePlaceAtBox(ScriptCtx* ctx) {
    s32 mid[3];
    Entity* ent = ctx->entity;
    Entity* first = ScriptSelectEntity(ent, ctx->regs[4]);
    Entity* second = ScriptSelectEntity(ent, ctx->regs[5]);
    s32 list = ctx->regs[6];
    s32 kind = ctx->regs[7];
    EntityData* data;
    EntityData* secondData;
    PathState* state;
    CollisionBox* box;
    s32 dx;
    s32 dz;
    s32 dist;
    s32 angle;
    s32 value;
    s32 i;

    if (list >= 8 || first == NULL || second == NULL) {
        return;
    }
    EntityCopyTransform(first, second, 0);
    data = first->data;
    box = data->boxLists[list];
    for (i = 0; i < data->boxCounts[list]; i++, box = box->next) {
        if (box->id == kind) {
            mid[0] = (box->bounds.min[0] + box->bounds.max[0]) >> 1;
            mid[1] = (box->bounds.min[1] + box->bounds.max[1]) >> 1;
            mid[2] = (box->bounds.min[2] + box->bounds.max[2]) >> 1;
            secondData = second->data;
            state = &secondData->pathState;
            value = data->pathState.angle;
            dx = mid[0] - state->x;
            dz = mid[2] - state->z;
            dist = ApproxDist2d(dx, dz);
            angle = Atan2(dx, dz) - value;
            angle = ABS(angle);
            if (angle < 0x400) {
                dist = -dist;
            }
            PathMove(state, dist, 0);
            state->y = mid[1];
            ent->matrix.t[1] = mid[1];
            return;
        }
    }
}

// Native 38: runs the frame point handler g_PointHandlers[register 6] on the
// point of id register 5 of the entity register 4 picks, as
// EntityListsRunPoints runs each point's own.
//! @bug Register 6 is not checked against POINT_HANDLER_COUNT.
void NativeRunPointHandler(ScriptCtx* ctx) {
    Entity* ent = ScriptSelectEntity(ctx->entity, ctx->regs[4]);
    EntityData* data;
    EntityPoint* spot;
    s32 kind;
    s32 handler;
    s32 i;

    if (ent == NULL) {
        return;
    }
    data = ent->data;
    kind = ctx->regs[5];
    handler = ctx->regs[6];
    spot = data->points;
    for (i = 0; i < data->boxCounts[BOX_POINTS]; i++, spot++) {
        if (spot->id == kind) {
            g_PointHandlers[handler](ent, data, spot);
            return;
        }
    }
}

// Native 19: a burst of particles of slot register 5: one up from the owner
// and register 4 times three outward in a ring, at 100, 25 and 50.
void NativeParticleRing(ScriptCtx* ctx) {
    s32 vel[3];
    s32 angle = 0;
    Entity* ent = ctx->entity;
    s32 count = ctx->regs[4];
    s32 slot = ctx->regs[5];
    s32 step;
    Particle* node;
    s32 i;

    vel[1] = -0x140000;
    vel[0] = 0;
    vel[2] = 0;
    step = 0x1000 / count;
    node = ParticleSpawn(slot, ent->matrix.t, vel, 0);
    if (node != NULL) {
        node->color.c.r = RngRange(0x5A, 0x80);
        node->color.c.g = RngRange(0x5A, 0x80);
        node->color.c.b = RngRange(0x5A, 0x80);
        node->accelY = 0xF000;
        node->sprite->scale = RngRange(0x380, 0x480);
    }
    for (i = 0; i < count; i++, angle += step) {
        vel[0] = (g_SinCosTable[angle & 0xFFF] >> 16) * 100;
        vel[1] = -0xC8000 - FIXED(RngRange(0x50, 0x78));
        vel[2] = (s16)g_SinCosTable[angle & 0xFFF] * 100;
        node = ParticleSpawn(slot, ent->matrix.t, vel, 0);
        if (node != NULL) {
            node->color.c.r = RngRange(0x40, 0x80);
            node->color.c.g = RngRange(0x40, 0x80);
            node->color.c.b = RngRange(0x40, 0x80);
            node->accelY = 0x10000;
            node->sprite->scale = RngRange(0x300, 0x400);
        }
        vel[0] = (g_SinCosTable[angle & 0xFFF] >> 16) * 25;
        vel[1] = (RngNext() & 0x7FFF) - 0x64000;
        vel[2] = (s16)g_SinCosTable[angle & 0xFFF] * 25;
        node = ParticleSpawn(slot, ent->matrix.t, vel, 0);
        if (node != NULL) {
            node->color.c.r = RngRange(0x40, 0x80);
            node->color.c.g = RngRange(0x40, 0x80);
            node->color.c.b = RngRange(0x40, 0x80);
            node->sprite->scale = RngRange(0x300, 0x400);
        }
        vel[0] = (g_SinCosTable[angle & 0xFFF] >> 16) * 50;
        vel[1] = -0x19000;
        vel[2] = (s16)g_SinCosTable[angle & 0xFFF] * 50;
        node = ParticleSpawn(slot, ent->matrix.t, vel, 0);
        if (node != NULL) {
            node->color.c.r = RngRange(0x40, 0x80);
            node->color.c.g = RngRange(0x40, 0x80);
            node->color.c.b = RngRange(0x40, 0x80);
            node->sprite->scale = RngRange(0x300, 0x400);
        }
    }
}

// Native 21: adds blue to this frame's screen flash (ScreenFlashDraw), more
// as the owner's props.rot[1] turns.
void NativeScreenFlashBlue(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;

    g_ScriptGlobals.vars.flashAddB +=
        10 + ((data->props.rot[1].angle & 0x7FF) >> 6);
}

// Native 20: shakes the camera (CameraShakeRequest) from the owner's place by
// register 4.
void NativeCameraShake(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;

    CameraShakeRequest(&ent->matrix.t[0], ctx->regs[4], 1);
}

// Native 22: one call in eight at random, register 4 particles of slot
// register 5 around the owner, thrown sideways (x) and down, slowing, fading.
void NativeSparks(ScriptCtx* ctx) {
    s32 pos[3];
    s32 vel[3];
    Particle* node;
    s32 value;
    s32 i;
    s32 count;
    s32 slot;
    Entity* ent = ctx->entity;

    if (RngNext() & 7) {
        return;
    }
    count = ctx->regs[4];
    slot = ctx->regs[5];
    for (i = 0; i < count; i++) {
        pos[0] = ent->matrix.t[0] + FIXED(RngRange(-100, 100));
        pos[1] = ent->matrix.t[1] + FIXED(RngRange(-100, 100));
        pos[2] = ent->matrix.t[2] + FIXED(RngRange(-100, 100));
        vel[0] = FIXED(RngRange(100, 150));
        vel[1] = FIXED(RngRange(80, 120));
        vel[2] = FIXED(RngRange(-5, 5));
        node = ParticleSpawn(slot, pos, vel, PARTICLE_LOOP | PARTICLE_FADE_END);
        if (node != NULL) {
            node->color.c.life = 0x78;
            node->color.c.r = RngRange(0x40, 0x80);
            node->color.c.g = RngRange(0x40, 0x80);
            node->color.c.b = RngRange(0x40, 0x80);
            value = RngRange(-3, -5);
            node->color.c.step[0] = value;
            node->color.c.step[1] = value;
            node->color.c.step[2] = value;
            node->accelX = -vel[0] >> 5;
            node->accelY = 0x20000;
            //! @bug The z drag takes the x speed (vel[0]), not vel[2].
            node->accelZ = -vel[0] >> 5;
            node->sprite->scale = RngRange(0x400, 0x500);
        }
    }
}

// Native 34: one still particle of SHEET_RING at the owner, whose fade, life,
// size and growth (sizes in percent) follow the native's index in the script.
void NativeRing(ScriptCtx* ctx) {
    s32 pos[3];
    s32 vel[3];
    Particle* node;
    Entity* ent;
    s32 fade = ScriptReadS8();
    s32 life = ScriptReadU8();
    u32 scale = (ScriptReadU8() << 8) / 100U;
    u32 scaleStep = (ScriptReadU8() << 8) / 100U;

    ent = ctx->entity;
    pos[0] = ent->matrix.t[0];
    pos[1] = ent->matrix.t[1];
    pos[2] = ent->matrix.t[2];
    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    node =
        ParticleSpawn(SHEET_RING, pos, vel, PARTICLE_LOOP | PARTICLE_FADE_END);
    if (node != NULL) {
        node->scaleStep = scaleStep;
        node->color.c.r = 0x30;
        node->color.c.g = 0x30;
        node->color.c.b = 0x40;
        node->color.c.step[0] = fade * 3 / 8;
        node->color.c.step[1] = fade * 3 / 8;
        node->color.c.step[2] = fade / 2;
        node->color.c.life = life * 2;
        node->sprite->scale = scale;
        node->rotX = 0x400;
    }
}

// Particle update 1.
void ParticleUpdateGrow(Particle* node) {
    node->sprite->scale += 0xC;
    if (node->sprite->scale > 0x180) {
        node->sprite->scale = 0x180;
    }
}

// Native 23: one particle of SHEET_RING shot along the owner's -z axis, turned
// to its path and spinning, that grows as it fades.
void NativeRingShot(ScriptCtx* ctx) {
    s32 pos[3];
    s32 vel[3];
    Particle* node;
    Entity* ent = ctx->entity;
    EntityData* data = ent->data;

    pos[0] = ent->matrix.t[0];
    pos[1] = ent->matrix.t[1];
    pos[2] = ent->matrix.t[2];
    vel[0] = FixedMulShift(ent->matrix.m[0][2], -0xC8000, 12);
    vel[1] = FixedMulShift(ent->matrix.m[1][2], -0xC8000, 12);
    vel[2] = FixedMulShift(ent->matrix.m[2][2], -0xC8000, 12);
    node =
        ParticleSpawn(SHEET_RING, pos, vel, PARTICLE_LOOP | PARTICLE_FADE_END);
    if (node != NULL) {
        node->color.c.r = 0x40;
        node->color.c.g = 0x80;
        node->color.c.b = 0x80;
        node->color.c.step[0] = -2;
        node->color.c.step[1] = -4;
        node->color.c.step[2] = -8;
        node->update = ParticleUpdateGrow;
        node->color.c.life = 0x20;
        node->sprite->flags |= SPRITE_ORIENTED;
        node->sprite->scale = 0x26;
        node->rotY = data->pathState.angle - 0x400;
        node->spinX = 0x71;
        node->spinY = 0xAA;
    }
}

// Native 24: what touched the owner's box is sent back toward its middle (in
// x and z) once it is less than 500 from its side.
void NativePullContactToCenter(ScriptCtx* ctx) {
    s32 pos[3][3];
    EntityData* data = ctx->entity->data;
    EntityData* otherData = data->contact->data;
    CollisionBox* otherBox = otherData->contactBox;
    CollisionBox* box = data->contactBox;
    s32 dist;

    pos[0][0] = (otherBox->bounds.min[0] + otherBox->bounds.max[0]) >> 13;
    pos[0][2] = (otherBox->bounds.min[2] + otherBox->bounds.max[2]) >> 13;
    pos[1][0] = (box->bounds.min[0] + box->bounds.max[0]) >> 13;
    pos[1][2] = (box->bounds.min[2] + box->bounds.max[2]) >> 13;
    pos[2][0] = pos[0][0] - pos[1][0];
    pos[2][2] = pos[0][2] - pos[1][2];
    dist = ApproxDist2d(pos[2][0], pos[2][2]);
    if ((box->bounds.max[0] >> 12) - pos[1][0] - 500 < dist) {
        otherData->props.velocity[0].speed = -pos[2][0] << 8;
        otherData->props.velocity[2].speed = -pos[2][2] << 8;
    }
}

// Native 25: register 4 particles of slot register 5 burst from what touched
// the owner, at up to register 6 in x and z and upward.
void NativeParticlesAtContact(ScriptCtx* ctx) {
    s32 pos[3];
    s32 vel[3];
    Particle* node;
    s32 i;
    s32 count = ctx->regs[4];
    s32 slot = ctx->regs[5];
    s32 spread = ctx->regs[6];
    EntityData* data = ctx->entity->data;
    Entity* other = data->contact;

    pos[0] = other->matrix.t[0];
    pos[1] = other->matrix.t[1];
    pos[2] = other->matrix.t[2];
    for (i = 0; i < count; i++) {
        vel[0] = FIXED(RngRange(-spread, spread));
        vel[1] = FIXED(-RngBelow(spread));
        vel[2] = FIXED(RngRange(-spread, spread));
        node = ParticleSpawn(slot, pos, vel, 0);
        if (node == NULL) {
            return;
        }
        if (slot == SHEET_BURST) {
            node->color.c.r = 0x20;
            node->color.c.b = 0x20;
        }
        node->accelY = 0x8000;
        node->sprite->scale = 0x200;
    }
}

// Native 26: lifts what touched the owner's box: 70 a tick in its lower half
// (or enough to halve a fast fall near its bottom), down to 35 at its top.
void NativeLiftContact(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    CollisionBox* box = data->contactBox;
    Entity* other = data->contact;
    EntityData* otherData = other->data;
    s32 height = box->bounds.max[1] - box->bounds.min[1];
    s32 top = height >> 12;
    s32 y = (other->matrix.t[1] - box->bounds.min[1]) >> 12;
    s32 half = height >> 13;
    s32 speed;

    if (y < half) {
        speed = FIXED((y * -35) / half - 35);
    } else if (top - (height >> 16) < y &&
               -(otherData->props.velocity[1].motion >> 1) < -0x46000) {
        speed = -otherData->props.velocity[1].motion >> 1;
    } else {
        speed = -0x46000;
    }
    otherData->props.fallDistance = 0;
    otherData->props.velocity[1].speedAdd += speed;
    if (!(otherData->props.flags & PROPS_ON_GROUND)) {
        otherData->props.state = STATE_LIFTED;
    }
}

// Native 27: now and then (every 32 frames, or when a random byte is below
// register 5) one particle of SHEET_BUBBLE within register 4 of the owner,
// rising for register 6 ticks (falling when it is negative).
void NativeBubble(ScriptCtx* ctx) {
    s32 pos[3];
    s32 vel[3];
    Particle* node;
    Entity* ent;
    s32 chance = RngNext() & 0xFF;
    s32 life = ctx->regs[6];
    s32 spread = ctx->regs[4];
    s32 rate = ctx->regs[5];

    if (!(g_LogicFrameCount & 0x1F) || chance < rate) {
        ent = ctx->entity;
        pos[0] = ent->matrix.t[0] + FIXED(RngRange(-spread, spread));
        pos[1] = ent->matrix.t[1];
        pos[2] = ent->matrix.t[2] + FIXED(RngRange(-spread, spread));
        vel[0] = 0;
        vel[1] = -0xC8000 - FIXED(RngBelow(100));
        if (life < 0) {
            vel[1] = -vel[1];
            life = -life;
        }
        vel[2] = 0;
        node = ParticleSpawn(SHEET_BUBBLE, pos, vel, PARTICLE_LOOP);
        if (node != NULL) {
            node->color.c.life = life;
            node->sprite->scale = (RngNext() & 0x3F) + 0x20;
            node->color.c.r = 0x40;
            node->color.c.g = 0x40;
            node->color.c.b = 0x37;
        }
    }
}

// Native 29: one particle of SHEET_GLOW launched along the owner's pitch and
// yaw at register 4 (+-0x20, random), fading fast.
void NativeGlowShot(ScriptCtx* ctx) {
    s32 pos[3];
    s32 vel[3];
    Particle* node;
    s32 sc1;
    s32 sc2;
    s32 pitch;
    s32 yaw;
    s32 speed;
    s32 value;
    Entity* ent = ctx->entity;
    EntityData* data = ent->data;

    pos[0] = ent->matrix.t[0];
    pos[1] = ent->matrix.t[1];
    pos[2] = ent->matrix.t[2];
    value = RngNext();
    pitch = data->props.rot[0].angle;
    speed = ctx->regs[4] - 0x20;
    yaw = data->props.rot[1].angle;
    sc1 = g_SinCosTable[pitch & 0xFFF];
    vel[1] = sc1 >> 16;
    vel[2] = (s16)sc1;
    sc2 = g_SinCosTable[yaw & 0xFFF];
    vel[0] = (vel[2] * (sc2 >> 16)) >> 12;
    vel[2] = (vel[2] * (s16)sc2) >> 12;
    speed += value & 0x3F;
    vel[0] += vel[0] * speed;
    vel[1] += vel[1] * speed;
    vel[2] += vel[2] * speed;
    node =
        ParticleSpawn(SHEET_GLOW, pos, vel, PARTICLE_LOOP | PARTICLE_FADE_END);
    if (node != NULL) {
        node->color.c.life = 0x78;
        // `value` is reused for the step, as in NativeSparks: a separate
        // local changes sched1's birth order.
        value = (RngNext() & 0x1F) + 0x60;
        node->color.c.r = value;
        node->color.c.g = value - 8;
        node->color.c.b = value - 0x10;
        value = RngRange(-12, -24);
        node->color.c.step[0] = value;
        node->color.c.step[1] = value;
        node->color.c.step[2] = value;
        node->sprite->scale = RngRange(0x180, 0x200);
    }
}

// Particle update 3.
void ParticleUpdateFadeOut(Particle* node) {
    if (node->color.c.r >= 0xE0) {
        node->color.c.step[0] = -0x10;
        node->color.c.step[1] = -0x10;
        node->color.c.step[2] = -0x10;
        node->update = NULL;
    }
}

// Particle update 2, of native 30's particles: once faded to dark the
// particle becomes SHEET_SMOKE (if loaded), brightening, drifting and slowing,
// then ParticleUpdateFadeOut.
void ParticleUpdateFlameToSmoke(Particle* node) {
    s32 value;

    if (node->color.c.r <= 0x14) {
        if ((node->sprite->sheet = g_SpriteTable[SHEET_SMOKE].sheet) == NULL) {
            node->color.c.life = 1;
        } else {
            node->sprite->frameStep = 0;
            node->color.c.life = 0x1E;
            node->color.c.r = 0x40;
            node->color.c.g = 0x40;
            node->color.c.b = 0x40;
            node->color.c.step[0] = 0x18;
            node->color.c.step[1] = 0x18;
            node->color.c.step[2] = 0x18;
            value = RngNext();
            if (value & 0x100) {
                value = (value & 0x3F) + 0x10;
            } else {
                value = -(value & 0x3F) - 0x10;
            }
            node->accelX = value << 7;
            node->velX -= FIXED(value);
            value = RngNext();
            if (value & 0x100) {
                value = (value & 0x3F) + 0x10;
            } else {
                value = -(value & 0x3F) - 0x10;
            }
            node->accelZ = value << 7;
            node->velZ -= FIXED(value);
            node->y -= node->velY;
            node->velY >>= 1;
            node->accelY = -node->velY >> 5;
        }
        node->update = ParticleUpdateFadeOut;
        node->scaleStep = 0;
    }
}

// Native 30: every fourth frame a particle of SHEET_FLAME along the owner's
// pitch and yaw at about a quarter of register 4, fading by register 7 a tick
// (its update is ParticleUpdateFlameToSmoke when register 5 is set), and while
// the owner is PROPS_COLLIDABLE four growing attack boxes along that line.
void NativeFlameJet(ScriptCtx* ctx) {
    s32 pos[3];
    s32 vel[3];
    KxpsBox rec;
    Particle* node;
    s32 sc1;
    s32 sc2;
    s32 pitch;
    s32 yaw;
    s32 speed;
    s32 value;
    s32 fade;
    s32 i;
    Entity* ent = ctx->entity;
    EntityData* data = ent->data;

    pos[0] = ent->matrix.t[0];
    pos[1] = ent->matrix.t[1];
    pos[2] = ent->matrix.t[2];
    value = RngNext();
    pitch = data->props.rot[0].angle;
    speed = ctx->regs[4] - 0x20;
    yaw = data->props.rot[1].angle;
    fade = -ctx->regs[7];
    sc1 = g_SinCosTable[pitch & 0xFFF];
    vel[1] = sc1 >> 16;
    vel[2] = (s16)sc1;
    sc2 = g_SinCosTable[yaw & 0xFFF];
    vel[0] = (vel[2] * (sc2 >> 16)) >> 12;
    vel[2] = (vel[2] * (s16)sc2) >> 12;
    speed += value & 0x3F;
    vel[0] += (vel[0] * speed) >> 2;
    vel[1] += (vel[1] * speed) >> 2;
    vel[2] += (vel[2] * speed) >> 2;
    if (!(g_LogicFrameCount & 3)) {
        node = ParticleSpawn(
            SHEET_FLAME, pos, vel, PARTICLE_LOOP | PARTICLE_FADE_END);
        if (node != NULL) {
            if (ctx->regs[5] != 0) {
                node->update = ParticleUpdateFlameToSmoke;
            }
            node->color.c.life = 0x78;
            node->scaleStep = 0x19;
            node->color.c.r = 0xC0;
            node->color.c.g = 0xC0;
            node->color.c.b = 0xC0;
            node->color.c.step[0] = fade;
            node->color.c.step[1] = fade;
            node->color.c.step[2] = fade * 2;
            node->accelY = (node->velY >> 5) + (node->velY >> 3);
            node->spinZ = (RngNext() & 0x1F) + 0x14;
            if (g_LogicFrameCount & 4) {
                node->spinZ = -node->spinZ;
            }
            node->sprite->scale = RngRange(0x33, 0x80);
        }
    }
    if (data->props.flags & PROPS_COLLIDABLE) {
        rec.type = BOX_ATTACK;
        rec.id = 100;
        rec.halfX = 0xC0;
        rec.halfY = 0xC0;
        rec.halfZ = 0xC0;
        rec.centerX.half = 0;
        rec.centerY.half = 0;
        rec.centerZ.half = 0;
        for (i = 4; i != 0; i--) {
            CollisionBoxAdd(data, ent->matrix.t, &rec);
            rec.centerX.half += vel[0] >> 9;
            rec.centerY.half += vel[1] >> 9;
            rec.centerZ.half += vel[2] >> 9;
            rec.halfX += 0xC8;
            rec.halfY += 0xC8;
            rec.halfZ += 0xC8;
        }
    }
}

// The 12 points of the light cone, as offsets from the owner in world axes,
// with the GTE left ready to project them (the camera's rotation, the owner's
// place in view space): a ring of 6 at register 5's radius, register 4 below,
// and a ring of 6 at register 6's, 0x2000 below, pulled in to stop at the
// ground; both tilt with props.rot[0] and turn with the path.
void LightConeBuild(
    ScriptCtx* ctx, Entity* ent, EntityData* data, LightConePoint* points) {
    VECTOR pos;
    VECTOR v;
    s32 height;
    s32 radius;
    s32 groundRadius;
    s32 angle;
    s32 step;
    s32 limit;
    s32 over;
    s32 i;

    height = ctx->regs[4];
    radius = ctx->regs[5];
    groundRadius = ctx->regs[6];
    pos.vx = ent->matrix.t[0] >> 12;
    pos.vy = ent->matrix.t[1] >> 12;
    pos.vz = ent->matrix.t[2] >> 12;
    gte_SetRotMatrix(g_CameraMatrix);
    RotateVectorLarge(&pos, &pos);
    pos.vx += g_CameraMatrix->t[0];
    pos.vy += g_CameraMatrix->t[1];
    pos.vz += g_CameraMatrix->t[2];
    gte_SetTransVector(&pos);
    angle = 0;
    step = -0x1000 / 6;
    limit = (data->pathState.groundY - data->pathState.y) >> 12;
    for (i = 0; i < 6; i++) {
        v.vx = ((g_SinCosTable[angle & 0xFFF] >> 16) * radius) >> 12;
        v.vy = height;
        v.vz = ((s16)g_SinCosTable[angle & 0xFFF] * radius) >> 12;
        VectorRotateX(&v.vx, data->props.rot[0].angle);
        VectorRotateY(&v.vx, data->pathState.angle);
        angle += step;
        points->v.vx = v.vx;
        points->v.vy = v.vy;
        points->v.vz = v.vz;
        points++;
    }
    angle = 0;
    step = -0x1000 / 6;
    for (i = 0; i < 6; i++) {
        v.vx = ((g_SinCosTable[angle & 0xFFF] >> 16) * groundRadius) >> 12;
        v.vy = 0x2000;
        v.vz = ((s16)g_SinCosTable[angle & 0xFFF] * groundRadius) >> 12;
        VectorRotateX(&v.vx, data->props.rot[0].angle);
        VectorRotateY(&v.vx, data->pathState.angle);
        over = v.vy - limit;
        if (over > 0) {
            points->v.vx = ((0x2000 - over) * v.vx) >> 13;
            points->v.vy = limit;
            points->v.vz = ((0x2000 - over) * v.vz) >> 13;
        } else {
            points->v.vx = v.vx;
            points->v.vy = v.vy;
            points->v.vz = v.vz;
        }
        angle += step;
        points++;
    }
}

// The cone's touch boxes: one at its foot (the middle of points 6 and 9, as
// wide as the ring) and one half as wide halfway up.
void LightConeAddBoxes(Entity* ent, EntityData* data, LightConePoint* points) {
    KxpsBox arg;
    s32 x;
    s32 z;
    s32 size;

    arg.type = BOX_TOUCH;
    arg.id = 100;
    arg.centerX.half = x = (points[6].v.vx + points[9].v.vx) >> 1;
    arg.centerY.half = (points[6].v.vy + points[9].v.vy) >> 1;
    arg.centerZ.half = z = (points[6].v.vz + points[9].v.vz) >> 1;
    size = ApproxDist2d(points[6].v.vx - x, points[6].v.vz - z);
    arg.halfY = 0x400;
    arg.halfX = arg.halfZ = size;
    CollisionBoxAdd(data, ent->matrix.t, &arg);
    arg.centerX.half = ((points[6].v.vx + points[9].v.vx) +
                        (points[0].v.vx + points[3].v.vx)) >>
                       2;
    arg.centerZ.half = ((points[6].v.vz + points[9].v.vz) +
                        (points[0].v.vz + points[3].v.vz)) >>
                       2;
    arg.centerY.half = (points[6].v.vy + points[0].v.vy) >> 1;
    arg.halfY = 0x200;
    arg.halfX = arg.halfZ = size - (size >> 1);
    CollisionBoxAdd(data, ent->matrix.t, &arg);
}

// Projects the 12 points (RTPT, three at a time) and draws the six sides,
// pale blue (0x50, 0x68, 0x80) at the top ring and dark at the ground, added
// to the screen (texture page 0x20: semi-transparency mode 1).
void LightConeDraw(LightConePoint* points) {
    LightConeStyle style;
    LightConeQuad* prim;
    LightConePoint* p;
    s32 i;

    prim = HeapAllocTop(6 * sizeof(LightConeQuad));
    if (prim == NULL) {
        return;
    }
    HeapFreeDeferred(prim);
    for (p = points, i = 0; i < 12; i += 3, p += 3) {
        gte_ldv3(&p[0], &p[1], &p[2]);
        gte_rtpt();
        gte_stsxy3(&p[0], &p[1], &p[2]);
        gte_stsz3(&p[0].screen.sz, &p[1].screen.sz, &p[2].screen.sz);
    }
    style.tpage = 0x20;
    style.rgb[0] = 0x806850;
    style.rgb[1] = 0x806850;
    style.rgb[2] = 0x101010;
    style.rgb[3] = 0x101010;
    LightConeQuadDraw(
        &points[0], &points[1], &points[6], &points[7], prim, &style);
    prim++;
    LightConeQuadDraw(
        &points[1], &points[2], &points[7], &points[8], prim, &style);
    prim++;
    LightConeQuadDraw(
        &points[2], &points[3], &points[8], &points[9], prim, &style);
    prim++;
    LightConeQuadDraw(
        &points[3], &points[4], &points[9], &points[10], prim, &style);
    prim++;
    LightConeQuadDraw(
        &points[4], &points[5], &points[10], &points[11], prim, &style);
    prim++;
    LightConeQuadDraw(
        &points[5], &points[0], &points[11], &points[6], prim, &style);
}

// The cone's pauseDraw hook, which EntityListsPauseDraw runs while the game is
// paused: the owner's main thread holds the registers.
void LightConeDrawHook(Entity* ent) {
    LightConePoint points[12];
    EntityData* data = ent->data;

    LightConeBuild(&data->mainThread, ent, data, points);
    LightConeDraw(points);
}

// Native 31: a cone of light under the owner (CRYSTAL_LIGHT1 to 3 in the
// demo), which touches what stands in it.
void NativeLightCone(ScriptCtx* ctx) {
    LightConePoint points[12];
    Entity* ent = ctx->entity;
    EntityData* data = ent->data;

    data->pauseDraw = LightConeDrawHook;
    LightConeBuild(ctx, ent, data, points);
    LightConeAddBoxes(ent, data, points);
    LightConeDraw(points);
}

// Draws one side when it faces the camera (NCLIP) and its depth is in the
// ordering table's range. Its draw mode is linked after it, so the GPU runs
// it first.
void LightConeQuadDraw(
    LightConePoint* p0, LightConePoint* p1, LightConePoint* p2,
    LightConePoint* p3, LightConeQuad* prim, LightConeStyle* style) {
    s32 value;
    u32* ot;

    gte_ldsxy3(p0->screen.sxy, p1->screen.sxy, p2->screen.sxy);
    gte_nclip();
    gte_stopz(&value);
    if (value <= 0) {
        return;
    }
    gte_ldsz4(p0->screen.sz, p1->screen.sz, p2->screen.sz, p3->screen.sz);
    gte_avsz4();
    gte_stotz(&value);
    if (value < g_Screen.minOtz || value > g_Screen.maxOtz) {
        return;
    }
    setSXY0(&prim->poly, p0->screen.sxy);
    setSXY1(&prim->poly, p1->screen.sxy);
    setSXY2(&prim->poly, p2->screen.sxy);
    setSXY3(&prim->poly, p3->screen.sxy);
    setRGBC0(&prim->poly, style->rgb[0]);
    setRGBP1(&prim->poly, style->rgb[1]);
    setRGBP2(&prim->poly, style->rgb[2]);
    setRGBP3(&prim->poly, style->rgb[3]);
    prim->poly.code = 0x3A;
    ot = DAT_800779A4[0];
    prim->poly.tag = ot[value] | 0x08000000;
    ot[value] = (u32)&prim->poly & 0xFFFFFF;
    setDrawTPage(&prim->tpage, 1, 1, style->tpage);
    ot = DAT_800779A4[0];
    prim->tpage.tag = ot[value] | (prim->tpage.tag & 0xFF000000);
    ot[value] = (u32)&prim->tpage & 0xFFFFFF;
}

// Native 32: on the ground or a solid the owner spins about x as a wheel of
// diameter register 5 (props.height when register 4 is -1) would at speed 32
// (25734 is pi in 3.13), and sets PROPS_PATH_YAW. No script found calls it.
//! @bug 32 / circumference is in turns, not in 4096ths of one: 0 for any
//! diameter over 10.
void NativeSpinAsWheel(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    s32 diameter;
    s32 circumference;

    if (ctx->regs[4] == -1) {
        diameter = data->props.height;
    } else {
        diameter = ctx->regs[5];
    }
    if (data->props.flags & (PROPS_ON_GROUND | PROPS_ON_SOLID)) {
        data->props.rot[0].flags |= ROT_STOP_AT_TARGET | ROT_SPIN;
        circumference = (diameter * 25734) >> 13;
        if (circumference != 0) {
            data->props.rot[0].speed = 32 / circumference;
        } else {
            data->props.rot[0].speed = 32;
        }
        data->props.rot[0].target = data->props.rot[0].speed;
        if (!(data->props.prevFlags & (PROPS_ON_GROUND | PROPS_ON_SOLID))) {
            data->props.rot[0].speed += RngNext() & 0x3F;
        }
        data->props.flags |= PROPS_PATH_YAW;
    }
}

// Native 33: the owner's slope becomes that of the ground between it and
// register 4 ahead of it.
//! @bug `height` of `state` is unset, as in PointGroundBolt.
void NativeMeasureSlope(ScriptCtx* ctx) {
    PathState state;
    EntityData* data = ctx->entity->data;
    s32 ahead = ctx->regs[4];

    if (data->props.facing == -1) {
        ahead = -ahead;
    }
    PathStateCopy(&data->pathState, &state);
    PathMove(&state, FIXED(ahead), 0);
    data->pathState.slope =
        Atan2((data->pathState.groundY - state.groundY) >> 12, -ahead);
}

// Native 35: TextPrint of the string at register 7 in the class's script data
// at (register 4, register 5) in colour register 6.
void NativeTextPrint(ScriptCtx* ctx) {
    TextPrint(
        ctx->base + ctx->regs[7], ctx->regs[4], ctx->regs[5], ctx->regs[6]);
}

// Native 48: as native 35 through TextQueue, in font register 0.
void NativeTextQueue(ScriptCtx* ctx) {
    s32 x = ctx->regs[4];
    s32 y = ctx->regs[5];
    s32 color = ctx->regs[6];
    s32 font = ctx->regs[0];

    TextQueue(ctx->base + ctx->regs[7], x, y, color, font);
}

// Native 49: register 4 becomes the width of the string at register 4 in the
// class's script data, in font register 5.
void NativeTextWidth(ScriptCtx* ctx) {
    ctx->regs[4] = TextWidth(ctx->base + ctx->regs[4], ctx->regs[5]);
}

// Native 36: prints register 7 at (register 4, register 5) in colour
// register 6's low byte, in hex when register 6 is negative.
void NativeTextPrintNumber(ScriptCtx* ctx) {
    s32 x = ctx->regs[4];
    s32 y = ctx->regs[5];
    s32 color = ctx->regs[6];
    s32 value = ctx->regs[7];

    if (color < 0) {
        sprintf(g_PrintBuffer, g_HexFormat, value);
    } else {
        sprintf(g_PrintBuffer, g_DecimalFormat, value);
    }
    TextPrint(g_PrintBuffer, x, y, color & 0xFF);
}

// NativeOscillate's flags over the axes, in register 7.
#define OSCILLATE_NO_MOVE 0x10000000
#define OSCILLATE_RETURN 0x20000000
#define OSCILLATE_ROT 0x40000000

// Native 39: a wave of amplitude register 4, frequency register 5 and phase
// register 6 on the owner: a sine when register 7 is negative, else a
// triangle. Register 7's AXIS_* bits pick the axes, of the rotation with
// OSCILLATE_ROT, else of the position around the owner's spawn point (as a
// speed); OSCILLATE_RETURN also returns the wave in registers 4 and 5 and
// OSCILLATE_NO_MOVE moves nothing.
void NativeOscillate(ScriptCtx* ctx) {
    s32 value;
    EntityData* data = ctx->entity->data;
    s32 amp = ctx->regs[4];
    s32 freq = ctx->regs[5];
    s32 phase = ctx->regs[6];
    s32 flags = ctx->regs[7];
    PathState* state = &data->pathState;

    if (amp == 0) {
        return;
    }
    if (flags < 0) {
        value = ((g_LogicFrameCount * freq) >> 16) + phase;
        value = (g_SinCosTable[value & 0xFFF] >> 16) << 4;
        if (flags & OSCILLATE_RETURN) {
            ctx->regs[5] = value;
        }
        value = value * (amp >> 1);
    } else {
        value = (((g_LogicFrameCount * freq) >> 20) + (phase << 1)) & 0x1FF;
        if (value >= 0x100) {
            value = 0x200 - value;
        }
        if (flags & OSCILLATE_RETURN) {
            ctx->regs[5] = value;
        }
        value *= amp << 8;
        value -= amp << 15;
    }
    value &= 0xFFFF0000;
    if (flags & OSCILLATE_RETURN) {
        ctx->regs[4] = value;
    }
    if (flags & OSCILLATE_NO_MOVE) {
        return;
    }
    if (flags & OSCILLATE_ROT) {
        if (flags & AXIS_X) {
            data->props.rot[0].angle = value >> 16;
            data->props.rot[0].target = value >> 16;
        }
        if (flags & AXIS_Y) {
            data->props.rot[1].angle = value >> 16;
            data->props.rot[1].target = value >> 16;
        }
        if (flags & AXIS_Z) {
            data->props.rot[2].angle = value >> 16;
            data->props.rot[2].target = value >> 16;
        }
    } else {
        //! @bug The x speed replaces the wave: with AXIS_X set, AXIS_Y and
        //! AXIS_Z add that speed, not the wave, to the spawn point.
        if (flags & AXIS_X) {
            value = FIXED(data->spawnPoint->x) + value - state->x;
            data->props.velocity[0].speed = value;
        }
        if (flags & AXIS_Y) {
            data->props.velocity[1].speed =
                FIXED(data->spawnPoint->y) + value - state->y;
        }
        if (flags & AXIS_Z) {
            data->props.velocity[2].speed =
                FIXED(data->spawnPoint->z) + value - state->z;
        }
    }
}

// Native 40, on the circle of the target's GEAR_VAR_RADIUS around it (x along
// the path, y). Register 4 picks the ORBIT_* and takes its answer.
void NativeOrbitTarget(ScriptCtx* ctx) {
    s32 value;
    s32 offset;
    s32 angle;
    EntityData* data = ctx->entity->data;
    EntityData* targetData = data->target.entity->data;
    s32 radius = targetData->unk160[GEAR_VAR_RADIUS];

    switch (ctx->regs[4]) {
    case ORBIT_IS_INSIDE:
        offset = data->target.distance;
        ctx->regs[4] =
            (ApproxDist2d(
                 data->pathState.y - targetData->pathState.y, ABS(offset)) >>
             12) < radius;
        break;
    case ORBIT_GET_ANGLE:
        value = data->target.distance;
        if (data->target.side == 1) {
            value = -value;
        }
        angle = Atan2(data->pathState.y - targetData->pathState.y, value) -
                targetData->props.rot[0].angle;
        ctx->regs[4] = angle;
        break;
    case ORBIT_PLACE:
        angle = ctx->regs[5] + targetData->props.rot[0].angle;
        value = (s16)g_SinCosTable[angle & 0xFFF] * radius;
        PathStateCopy(&targetData->pathState, &data->pathState);
        PathMove(&data->pathState, value, 0);
        data->pathState.y = (g_SinCosTable[angle & 0xFFF] >> 16) * radius +
                            targetData->pathState.y;
        break;
    }
}

// Particle update 4: drifts at random in x and z (within 0x19 a tick), and at
// the end of its life becomes SHEET_BURST for 100 more ticks.
void ParticleUpdateDriftThenBurst(Particle* node) {
    if (!(g_LogicFrameCount & 0xF)) {
        node->accelX = (RngNext() & 1) ? -0x2000 : 0x2000;
        node->accelZ = (RngNext() & 1) ? -0x2000 : 0x2000;
    }
    if (node->velX > 0x19000 && node->accelX > 0) {
        node->accelX = -0x2000;
    }
    if (node->velX < -0x19000 && node->accelX < 0) {
        node->accelX = 0x2000;
    }
    if (node->velZ > 0x19000 && node->accelZ > 0) {
        node->accelZ = -0x2000;
    }
    if (node->velZ < -0x19000 && node->accelZ < 0) {
        node->accelZ = 0x2000;
    }
    if (node->color.c.life == 1) {
        if ((node->sprite->sheet = g_SpriteTable[SHEET_BURST].sheet) != NULL) {
            node->flags = 0;
            node->sprite->scale = 0x100;
            node->sprite->framePos = 0;
            node->sprite->frameStep = 0x200;
            node->color.c.r = 0x30;
            node->color.c.g = 0x30;
            node->color.c.b = 0x40;
            node->color.c.life = 100;
            node->update = NULL;
        }
    }
}

// Particle update 5: rotates the colour bytes and their steps one place down.
void ParticleUpdateCycleColor(Particle* node) {
    // One temporary for both: with one each the registers change.
    s16 first;

    first = node->color.c.r;
    node->color.c.r = node->color.c.g;
    node->color.c.g = node->color.c.b;
    node->color.c.b = first;
    first = node->color.c.step[0];
    node->color.c.step[0] = node->color.c.step[1];
    node->color.c.step[1] = node->color.c.step[2];
    node->color.c.step[2] = first;
}

// Particle update 6: at the end of its life the particle stops and becomes
// SHEET_SMOKE_PUFF for 100 more ticks.
void ParticleUpdatePuffOnEnd(Particle* node) {
    if (node->color.c.life == 1) {
        if ((node->sprite->sheet = g_SpriteTable[SHEET_SMOKE_PUFF].sheet) !=
            NULL) {
            node->flags = 0;
            node->sprite->scale = 0x100;
            node->sprite->framePos = 0;
            node->sprite->frameStep = 0x100;
            node->color.c.r = 0x20;
            node->color.c.g = 0x20;
            node->color.c.b = 0;
            node->velX = 0;
            node->velY = 0;
            node->velZ = 0;
            node->accelX = 0;
            node->accelY = 0;
            node->accelZ = 0;
            node->rotZ = RngNext();
            node->color.c.life = 100;
            node->update = NULL;
        }
    }
}

// Particle update 7: a random dim colour and a jitter in x and y each tick.
void ParticleUpdateFlicker(Particle* node) {
    node->color.c.r = RngNext() & 0x7F;
    node->color.c.g = RngNext() & 0x7F;
    node->color.c.b = RngNext() & 0x7F;
    node->x += s_ParticleJitter[(((s32)node >> 4) + g_LogicFrameCount) & 0xF];
    node->y +=
        s_ParticleJitter[(((s32)node >> 4) + g_LogicFrameCount + 8) & 0xF];
}

// Particle update 8: a particle that has not faded to black bounces at the end
// of its life, with 1000 more ticks.
void ParticleUpdateBounce(Particle* node) {
    if (node->color.c.life == 1 && (node->color.word.word & 0xFFFFFF)) {
        node->color.c.life = 1000;
        node->velY = -node->velY / 2;
    }
}

// Particle update 9: at the end of its life the particle becomes SHEET_BURST,
// three times as large, and bounces, for 100 more ticks.
void ParticleUpdateBounceBurst(Particle* node) {
    if (node->color.c.life == 1) {
        if ((node->sprite->sheet = g_SpriteTable[SHEET_BURST].sheet) != NULL) {
            node->flags = 0;
            node->sprite->scale = 0x300;
            node->sprite->framePos = 0;
            node->sprite->frameStep = 0x100;
            node->velY = -node->velY / 2;
            node->rotZ = RngNext();
            node->color.c.life = 100;
            node->update = NULL;
        }
    }
}

// Particle update 10: s_EndBurstEmitter at the end of the particle's life,
// turned by the angle in its `arg`.
void ParticleUpdateBurstOnEnd(Particle* node) {
    if (node->color.c.life == 1) {
        ParticleEmit(&s_EndBurstEmitter, NULL, &node->x, node->arg.val);
    }
}

// Particle update 11: the emitter in the particle's `arg` at the end of its
// life.
void ParticleUpdateEmitOnEnd(Particle* node) {
    if (node->color.c.life == 1) {
        ParticleEmit(node->arg.ptr, NULL, &node->x, 0);
    }
}

// Sets parameter `field` (EMIT_*) of s_LastParticle, a member of the node or
// of its sprite: PARTICLE_CMD_SET_PARAM.
void ParticleSetParam(s32 field, s32 value) {
    switch (field) {
    case EMIT_R:
        s_LastParticle->color.c.r = value;
        break;
    case EMIT_G:
        s_LastParticle->color.c.g = value;
        break;
    case EMIT_B:
        s_LastParticle->color.c.b = value;
        break;
    case EMIT_RFADE:
        s_LastParticle->color.c.step[0] = value;
        break;
    case EMIT_GFADE:
        s_LastParticle->color.c.step[1] = value;
        break;
    case EMIT_BFADE:
        s_LastParticle->color.c.step[2] = value;
        break;
    case EMIT_X:
        s_LastParticle->x = value;
        break;
    case EMIT_Y:
        s_LastParticle->y = value;
        break;
    case EMIT_Z:
        s_LastParticle->z = value;
        break;
    case EMIT_VX:
        s_LastParticle->velX = value;
        break;
    case EMIT_VY:
        s_LastParticle->velY = value;
        break;
    case EMIT_VZ:
        s_LastParticle->velZ = value;
        break;
    case EMIT_AX:
        s_LastParticle->accelX = value;
        break;
    case EMIT_AY:
        s_LastParticle->accelY = value;
        break;
    case EMIT_AZ:
        s_LastParticle->accelZ = value;
        break;
    case EMIT_SCALE_ADJ:
        s_LastParticle->scaleStep = value;
        break;
    case EMIT_LIFESPAN:
        s_LastParticle->color.c.life = value;
        break;
    case EMIT_ROTX:
        s_LastParticle->rotX = value;
        break;
    case EMIT_ROTY:
        s_LastParticle->rotY = value;
        break;
    case EMIT_ROTZ:
        s_LastParticle->rotZ = value;
        break;
    case EMIT_ROTINCX:
        s_LastParticle->spinX = value;
        break;
    case EMIT_ROTINCY:
        s_LastParticle->spinY = value;
        break;
    case EMIT_ROTINCZ:
        s_LastParticle->spinZ = value;
        break;
    case EMIT_FLAGS:
        s_LastParticle->flags = value;
        break;
    case EMIT_ANIM:
        s_LastParticle->sprite->sheet = g_SpriteTable[value].sheet;
        break;
    case EMIT_SCALE:
        s_LastParticle->sprite->scale = value;
        break;
    case EMIT_ANIMSPEED:
        s_LastParticle->sprite->frameStep = value;
        break;
    case EMIT_FRAME_POS:
        s_LastParticle->sprite->framePos = value;
        break;
    case EMIT_UPDATE:
        s_LastParticle->update = s_ParticleUpdates[value];
        break;
    case EMIT_SPRITE_FLAGS:
        s_LastParticle->sprite->flags = value;
        break;
    }
}

// The parameter `field` of s_LastParticle (0 for one it has not):
// PARTICLE_CMD_GET_PARAM.
s32 ParticleGetParam(s32 field) {
    switch (field) {
    case EMIT_R:
        return s_LastParticle->color.c.r;
    case EMIT_G:
        return s_LastParticle->color.c.g;
    case EMIT_B:
        return s_LastParticle->color.c.b;
    case EMIT_RFADE:
        return s_LastParticle->color.c.step[0];
    case EMIT_GFADE:
        return s_LastParticle->color.c.step[1];
    case EMIT_BFADE:
        return s_LastParticle->color.c.step[2];
    case EMIT_X:
        return s_LastParticle->x;
    case EMIT_Y:
        return s_LastParticle->y;
    case EMIT_Z:
        return s_LastParticle->z;
    case EMIT_VX:
        return s_LastParticle->velX;
    case EMIT_VY:
        return s_LastParticle->velY;
    case EMIT_VZ:
        return s_LastParticle->velZ;
    case EMIT_AX:
        return s_LastParticle->accelX;
    case EMIT_AY:
        return s_LastParticle->accelY;
    case EMIT_AZ:
        return s_LastParticle->accelZ;
    case EMIT_SCALE_ADJ:
        return s_LastParticle->scaleStep;
    case EMIT_LIFESPAN:
        return s_LastParticle->color.c.life;
    case EMIT_ROTX:
        return s_LastParticle->rotX;
    case EMIT_ROTY:
        return s_LastParticle->rotY;
    case EMIT_ROTZ:
        return s_LastParticle->rotZ;
    case EMIT_ROTINCX:
        return s_LastParticle->spinX;
    case EMIT_ROTINCY:
        return s_LastParticle->spinY;
    case EMIT_ROTINCZ:
        return s_LastParticle->spinZ;
    case EMIT_FLAGS:
        return s_LastParticle->flags;
    case EMIT_SCALE:
        return s_LastParticle->sprite->scale;
    case EMIT_ANIMSPEED:
        return s_LastParticle->sprite->frameStep;
    case EMIT_FRAME_POS:
        return s_LastParticle->sprite->framePos;
    case EMIT_SPRITE_FLAGS:
        return s_LastParticle->sprite->flags;
    }
    return 0;
}

// Sets `dst` (op `=` or `+=`) from params[i], randomised when bit i of
// `random` is set.
#define PARAM(dst, op, desc, random, i)                                        \
    if ((random) & (1 << (i))) {                                               \
        dst op(desc)->u.params[i].base +                                       \
            RngBelow((desc)->u.params[i].range + 1) *                          \
                (desc)->u.params[i].step;                                      \
    } else {                                                                   \
        dst op(desc)->u.params[i].base;                                        \
    }

// `vel` (20.12) at `speed` along the angle `xrot` from straight down, turned
// by `zrot` about y: the launch of ParticleEmit and NativeParticle.
#define LAUNCH_VELOCITY(vel, speed, xrot, zrot)                                \
    {                                                                          \
        s32 value;                                                             \
        s32 value2;                                                            \
        s16 cos;                                                               \
        s32 sin;                                                               \
                                                                               \
        value = g_SinCosTable[(xrot) & 0xFFF];                                 \
        cos = value;                                                           \
        sin = value >> 16;                                                     \
        (vel)[1] = (speed) * cos;                                              \
        (vel)[2] = ((speed) * sin) >> 12;                                      \
        value2 = g_SinCosTable[(zrot) & 0xFFF];                                \
        cos = value2;                                                          \
        sin = value2 >> 16;                                                    \
        (vel)[0] = (vel)[2] * cos;                                             \
        (vel)[2] = (vel)[2] * sin;                                             \
    }

static inline void ParticleEmitLaunch(
    ParticleEmitter* desc, s32 random, s32* vel) {
    s32 speed;
    s32 xrot;
    s32 zrot;

    PARAM(speed, =, desc, random, EMIT_LAUNCHVEL)
    PARAM(xrot, =, desc, random, EMIT_LAUNCHXROT)
    PARAM(zrot, =, desc, random, EMIT_LAUNCHZROT)
    LAUNCH_VELOCITY(vel, speed, xrot, zrot)
}

static inline Entity* EntityPartAt(Entity* ent, u8 n) {
    Entity* part = ent->parts;

    while (--n != 0xFF && part != NULL) {
        part = part->next;
    }
    return part;
}

// The part's matrix with its translation in 20.12, as its entity's is.
static inline void PartMatrixFixed(Entity* part, MATRIX* mat) {
    mat->m[0][0] = part->matrix.m[0][0];
    mat->m[1][0] = part->matrix.m[1][0];
    mat->m[2][0] = part->matrix.m[2][0];
    mat->m[0][1] = part->matrix.m[0][1];
    mat->m[1][1] = part->matrix.m[1][1];
    mat->m[2][1] = part->matrix.m[2][1];
    mat->m[0][2] = part->matrix.m[0][2];
    mat->m[1][2] = part->matrix.m[1][2];
    mat->m[2][2] = part->matrix.m[2][2];
    mat->t[0] = FIXED(part->matrix.t[0]);
    mat->t[1] = FIXED(part->matrix.t[1]);
    mat->t[2] = FIXED(part->matrix.t[2]);
}

static inline void ParticleEmitColor(
    ParticleEmitter* desc, s32 random, s32 enable) {
    if (enable & (1 << EMIT_R)) {
        PARAM(s_LastParticle->color.c.r, =, desc, random, EMIT_R)
    }
    if (enable & (1 << EMIT_G)) {
        PARAM(s_LastParticle->color.c.g, =, desc, random, EMIT_G)
    }
    if (enable & (1 << EMIT_B)) {
        PARAM(s_LastParticle->color.c.b, =, desc, random, EMIT_B)
    }
    if (enable & (1 << EMIT_RFADE)) {
        PARAM(s_LastParticle->color.c.step[0], =, desc, random, EMIT_RFADE)
    }
    if (enable & (1 << EMIT_GFADE)) {
        PARAM(s_LastParticle->color.c.step[1], =, desc, random, EMIT_GFADE)
    }
    if (enable & (1 << EMIT_BFADE)) {
        PARAM(s_LastParticle->color.c.step[2], =, desc, random, EMIT_BFADE)
    }
}

static inline void ParticleEmitRotation(
    ParticleEmitter* desc, s32 random, s32 enable) {
    if (enable & (1 << EMIT_ROTX)) {
        PARAM(s_LastParticle->rotX, =, desc, random, EMIT_ROTX)
    }
    if (enable & (1 << EMIT_ROTY)) {
        PARAM(s_LastParticle->rotY, =, desc, random, EMIT_ROTY)
    }
    if (enable & (1 << EMIT_ROTZ)) {
        PARAM(s_LastParticle->rotZ, =, desc, random, EMIT_ROTZ)
    }
    if (enable & (1 << EMIT_ROTINCX)) {
        PARAM(s_LastParticle->spinX, =, desc, random, EMIT_ROTINCX)
    }
    if (enable & (1 << EMIT_ROTINCY)) {
        PARAM(s_LastParticle->spinY, =, desc, random, EMIT_ROTINCY)
    }
    if (enable & (1 << EMIT_ROTINCZ)) {
        PARAM(s_LastParticle->spinZ, =, desc, random, EMIT_ROTINCZ)
    }
}

static inline void ParticleEmitParams(
    ParticleEmitter* desc, s32 random, s32 enable) {
    if (enable & (1 << EMIT_AX)) {
        PARAM(s_LastParticle->accelX, =, desc, random, EMIT_AX)
    }
    if (enable & (1 << EMIT_AY)) {
        PARAM(s_LastParticle->accelY, =, desc, random, EMIT_AY)
    }
    if (enable & (1 << EMIT_AZ)) {
        PARAM(s_LastParticle->accelZ, =, desc, random, EMIT_AZ)
    }
    ParticleEmitColor(desc, random, enable);
    if (enable & (1 << EMIT_SCALE_ADJ)) {
        PARAM(s_LastParticle->scaleStep, =, desc, random, EMIT_SCALE_ADJ)
    }
    if (enable & (1 << EMIT_LIFESPAN)) {
        PARAM(s_LastParticle->color.c.life, =, desc, random, EMIT_LIFESPAN)
    }
    ParticleEmitRotation(desc, random, enable);
    if (enable & (1 << EMIT_SCALE)) {
        PARAM(s_LastParticle->sprite->scale, =, desc, random, EMIT_SCALE)
    }
    if (enable & (1 << EMIT_ANIMSPEED)) {
        PARAM(
            s_LastParticle->sprite->frameStep, =, desc, random, EMIT_ANIMSPEED)
    }
}

static inline void ParticleEmitArg(ParticleEmitter* desc, Entity* ent) {
    switch (desc->flags & EMITTER_ARG_MODE) {
    case EMITTER_ARG_ENTITY:
        s_LastParticle->arg.ptr = ent;
        break;

    case EMITTER_ARG_FACING: {
        EntityData* owner = ent->data;

        s_LastParticle->arg.val =
            owner->props.rot[1].angle + owner->pathState.angle + 0x400;
        break;
    }
    case EMITTER_ARG_EMITTER:
        s_LastParticle->arg.ptr = (u8*)desc + desc->arg;
        break;

    default:
        s_LastParticle->arg.val = desc->arg;
        break;
    }
}

// Spawns params[EMIT_NUM] particles of the emitter `desc`, each with the
// enabled parameters: a launch speed along two angles, a start on a cone
// (CONESIZE out along CONEXROT and CONEZROT, the launch turned with it),
// offsets, all turned by `angle` about y (unless the sprite is SPRITE_SCREEN);
// then from `ent`'s part or frame point when the emitter names one, else from
// `origin`. s_LastParticle is the last one.
void ParticleEmit(ParticleEmitter* desc, Entity* ent, s32* origin, s32 angle) {
    s32 pos[3];
    s32 vel[3];
    s32 tmp[3];
    s32 tmp2[3];
    MATRIX mat;
    MATRIX out;
    s32 random;
    s32 enable;
    s32 count;
    Entity* child;
    EntityData* data;
    EntityPoint* spot;
    s32 i;
    s32 kind;

    random = desc->random;
    enable = desc->enable;
    PARAM(count, =, desc, random, EMIT_NUM)
    while (count != 0) {
        pos[0] = 0;
        pos[1] = 0;
        pos[2] = 0;
        if (enable & (1 << EMIT_LAUNCHVEL)) {
            ParticleEmitLaunch(desc, random, vel);
        } else {
            vel[0] = 0;
            vel[1] = 0;
            vel[2] = 0;
        }
        if (enable & (1 << EMIT_CONESIZE)) {
            s32 radius;
            s32 dist;
            s32 xrot;
            s32 zrot;
            s32 value;
            s32 value2;
            s32 cos;
            s32 sin;

            PARAM(radius, =, desc, random, EMIT_CONESIZE)
            PARAM(xrot, =, desc, random, EMIT_CONEXROT)
            PARAM(zrot, =, desc, random, EMIT_CONEZROT)
            value = g_SinCosTable[xrot & 0xFFF];
            sin = value >> 16;
            cos = (s16)value;
            tmp[0] = vel[0] >> 12;
            tmp[1] = vel[1] >> 12;
            tmp[2] = vel[2] >> 12;
            pos[1] += radius * cos;
            vel[1] = tmp[1] * cos - tmp[0] * sin;
            vel[0] = tmp[0] * cos + tmp[1] * sin;
            tmp[0] = vel[0] >> 12;
            // Two statements: set once, dist is scheduled later and the
            // block's registers shift by one.
            dist = radius * sin;
            dist >>= 12;
            value2 = g_SinCosTable[zrot & 0xFFF];
            sin = value2 >> 16;
            cos = (s16)value2;
            pos[0] += dist * cos;
            pos[2] += dist * sin;
            vel[0] = tmp[0] * cos - tmp[2] * sin;
            vel[2] = tmp[2] * cos + tmp[0] * sin;
        }
        if (enable & (1 << EMIT_X)) {
            PARAM(pos[0], +=, desc, random, EMIT_X)
        }
        if (enable & (1 << EMIT_Y)) {
            PARAM(pos[1], +=, desc, random, EMIT_Y)
        }
        if (enable & (1 << EMIT_Z)) {
            PARAM(pos[2], +=, desc, random, EMIT_Z)
        }
        if (enable & (1 << EMIT_VX)) {
            PARAM(vel[0], +=, desc, random, EMIT_VX)
        }
        if (enable & (1 << EMIT_VY)) {
            PARAM(vel[1], +=, desc, random, EMIT_VY)
        }
        if (enable & (1 << EMIT_VZ)) {
            PARAM(vel[2], +=, desc, random, EMIT_VZ)
        }
        if (!(desc->spriteFlags & SPRITE_SCREEN)) {
            s32 value;
            s16 cos;
            s16 sin;

            value = g_SinCosTable[angle & 0xFFF];
            cos = value;
            sin = value >> 16;
            tmp2[0] = pos[0] >> 12;
            tmp2[1] = pos[1] >> 12;
            tmp2[2] = pos[2] >> 12;
            tmp[0] = vel[0] >> 12;
            tmp[1] = vel[1] >> 12;
            tmp[2] = vel[2] >> 12;
            vel[0] = tmp[0] * cos + tmp[2] * sin;
            vel[2] = tmp[2] * cos - tmp[0] * sin;
            pos[0] = tmp2[0] * cos + tmp2[2] * sin;
            pos[2] = tmp2[2] * cos - tmp2[0] * sin;
        }
        if (desc->part >= 0 && ent != NULL) {
            child = EntityPartAt(ent, desc->part);
            if (child != NULL) {
                PartMatrixFixed(child, &mat);
                MatrixCompose(&ent->matrix, &mat, &out);
                pos[0] += out.t[0];
                pos[1] += out.t[1];
                pos[2] += out.t[2];
            } else {
                pos[0] += ent->matrix.t[0];
                pos[1] += ent->matrix.t[1];
                pos[2] += ent->matrix.t[2];
            }
        } else if (desc->refPoint >= 0 && ent != NULL) {
            data = ent->data;
            spot = data->points;
            kind = desc->refPoint;
            for (i = 0; i < data->boxCounts[BOX_POINTS]; i++, spot++) {
                if (spot->id == kind) {
                    pos[0] += spot->pos[0];
                    pos[1] += spot->pos[1];
                    pos[2] += spot->pos[2];
                    break;
                }
            }
            data = ent->data;
            if (i == data->boxCounts[BOX_POINTS]) {
                pos[0] += origin[0];
                pos[1] += origin[1];
                pos[2] += origin[2];
            }
        } else if (!(desc->spriteFlags & SPRITE_SCREEN)) {
            pos[0] += origin[0];
            pos[1] += origin[1];
            pos[2] += origin[2];
        }
        s_LastParticle = ParticleSpawn(desc->anim, pos, vel, desc->flags);
        if (s_LastParticle == NULL) {
            return;
        }
        ParticleEmitParams(desc, random, enable);
        s_LastParticle->update = s_ParticleUpdates[desc->update];
        s_LastParticle->sprite->flags |= desc->spriteFlags;
        ParticleEmitArg(desc, ent);
        count--;
    }
}

static inline void LastParticleMoveToPart(Entity* ent, EntityData* data, u8 n) {
    Entity* part = ent->parts;

    while (n-- != 0) {
        if (part->next == NULL) {
            break;
        }
        part = part->next;
    }
    if (part != NULL) {
        s_LastParticle->x = FIXED(part->matrix.t[0]) + data->pathState.x;
        s_LastParticle->y = FIXED(part->matrix.t[1]) + data->pathState.y;
        s_LastParticle->z = FIXED(part->matrix.t[2]) + data->pathState.z;
    }
}

static inline void LastParticleMoveToPoint(EntityData* data, s32 id) {
    EntityPoint* spot = data->points;
    s32 i;

    for (i = 0; i < data->boxCounts[BOX_POINTS]; i++, spot++) {
        if (spot->id == id) {
            s_LastParticle->x = spot->pos[0];
            s_LastParticle->y = spot->pos[1];
            s_LastParticle->z = spot->pos[2];
            break;
        }
    }
}

// The print of EmitterFieldSet's dump, empty in this build: only the dump's
// loops are left in the ROM, so which fields it named is deduced.
static inline void EmitterDumpField(char* name, s32 value) {}

// An unknown field dumps the emitter instead. `field` is then the word's index:
// with a local of its own the registers change.
static inline void EmitterFieldSet(
    ParticleEmitter* desc, s32 field, s32 value) {
    s32 i = field & 0xFF;

    if (i < EMIT_FLAGS) {
        s32* words = desc->u.words;

        words[i * 3 + (field >> 24)] = value;
    } else {
        switch (i) {
        case EMIT_FLAGS:
            desc->flags = value;
            break;

        case EMIT_ANIM:
            desc->anim = value;
            break;

        case EMIT_PART:
            desc->part = value;
            break;

        case EMIT_REF:
            desc->refPoint = value;
            break;

        case EMIT_ENABLE:
            desc->enable = value;
            break;

        case EMIT_RANDOM:
            desc->random = value;
            break;

        case EMIT_ARG:
            desc->arg = value;
            break;

        case EMIT_UPDATE:
            desc->update = value;
            break;

        default:
            for (i = 0; i < EMIT_UPDATE; i++) {
                if (i < EMIT_FLAGS) {
                    for (field = 0; field < 3; field++) {
                        if (desc->u.words[i * 3 + field] != 0) {
                            EmitterDumpField(s_ParticleParamNames[i],
                                             desc->u.words[i * 3 + field]);
                        }
                    }
                } else if (i == EMIT_FLAGS) {
                    EmitterDumpField(s_ParticleParamNames[i], desc->flags);
                } else if (i < EMIT_PART) {
                    EmitterDumpField(s_ParticleParamNames[i], desc->anim);
                } else if (i < EMIT_REF) {
                    EmitterDumpField(s_ParticleParamNames[i], desc->part);
                } else {
                    EmitterDumpField(s_ParticleParamNames[i], desc->refPoint);
                }
            }
            break;
        }
    }
}

static inline s32 EmitterFieldGet(ParticleEmitter* desc, s32 field) {
    if ((field & 0xFF) < EMIT_FLAGS) {
        s32* words = desc->u.words;

        return words[(field & 0xFF) * 3 + (field >> 24)];
    }
    switch (field & 0xFF) {
    case EMIT_FLAGS:
        return desc->flags;

    case EMIT_ANIM:
        return desc->anim;

    case EMIT_PART:
        return desc->part;

    case EMIT_REF:
        return desc->refPoint;

    case EMIT_ENABLE:
        return desc->enable;

    case EMIT_RANDOM:
        return desc->random;

    case EMIT_ARG:
        return desc->arg;

    case EMIT_UPDATE:
        return desc->update;

    default:
        return 0;
    }
}

// Native 41, the scripts' particle command: register 4 is a PARTICLE_CMD_*. An
// emitter is at the next stream halfword, an offset in the class's script data.
void NativeParticle(ScriptCtx* ctx) {
    s32 pos[3];
    s32 vel[3];
    s32 origin[3];
    Entity* ent;
    EntityData* data;
    Particle* node;

    ent = ctx->entity;
    data = ent->data;
    switch ((u8)ctx->regs[4]) {
    case PARTICLE_CMD_SPAWN:
        pos[0] = ent->matrix.t[0];
        pos[1] = ent->matrix.t[1];
        pos[2] = ent->matrix.t[2];
        {
            s32 speed;
            s32 xrot;
            s32 zrot;

            speed = ctx->regs[5];
            xrot = ctx->regs[6];
            zrot = ctx->regs[7];
            LAUNCH_VELOCITY(vel, speed, xrot, zrot)
        }
        node = ParticleSpawn(7, pos, vel, 0);
        s_LastParticle = node;
        if (node != NULL) {
            node->color.c.r = 0x80;
            node->color.c.life = 0x1E;
            node->scaleStep = 0;
            s_LastParticle->color.c.g = 0x80;
            s_LastParticle->color.c.b = 0x80;
            s_LastParticle->color.c.step[0] = 0;
            s_LastParticle->color.c.step[1] = 0;
            s_LastParticle->color.c.step[2] = 0;
            s_LastParticle->sprite->scale = 0x100;
        }
        break;
    case PARTICLE_CMD_SET_PARAM:
        if (s_LastParticle != NULL) {
            ParticleSetParam(ctx->regs[5], ctx->regs[6]);
        }
        break;
    case PARTICLE_CMD_GET_PARAM:
        if (s_LastParticle != NULL) {
            ctx->regs[ctx->regs[6]] = ParticleGetParam(ctx->regs[5]);
        }
        break;
    case PARTICLE_CMD_MOVE_TO_PART:
        if (s_LastParticle != NULL) {
            LastParticleMoveToPart(ent, data, ctx->regs[5]);
        }
        break;
    case PARTICLE_CMD_MOVE_TO_POINT:
        if (s_LastParticle != NULL) {
            LastParticleMoveToPoint(data, ctx->regs[5]);
        }
        break;
    case PARTICLE_CMD_EMIT:
        origin[0] = ent->matrix.t[0];
        origin[1] = ent->matrix.t[1];
        origin[2] = ent->matrix.t[2];
        ParticleEmit(
            (ParticleEmitter*)(ctx->base + ScriptReadU16()), ent, origin,
            data->props.rot[1].angle + data->pathState.angle + 0x400);
        break;
    case PARTICLE_CMD_SET_FIELD:
        EmitterFieldSet((ParticleEmitter*)(ctx->base + ScriptReadU16()),
                        ctx->regs[5], ctx->regs[6]);
        break;
    case PARTICLE_CMD_GET_FIELD: {
        ParticleEmitter* emitter =
            (ParticleEmitter*)(ctx->base + ScriptReadU16());

        ctx->regs[ctx->regs[6]] = EmitterFieldGet(emitter, ctx->regs[5]);
        break;
    }
    }
}

// Native 42: plays CD track register 4 (every level script starts its music
// with it), or stops the music for a negative one.
void NativeCdMusicPlay(ScriptCtx* ctx) {
    s32 track;

    track = ctx->regs[4];
    if (track < 0) {
        CdMusicStop();
        return;
    }
    CdMusicPlayTrack(track);
}

// Native 43: register 4 particles of slot register 5 thrown up from the
// owner, spinning, growing and fading.
void NativeParticlesThrownUp(ScriptCtx* ctx) {
    s32 vel[3];
    Particle* node;
    s32 i;
    Entity* ent = ctx->entity;
    s32 count = ctx->regs[4];
    s32 slot = ctx->regs[5];

    for (i = 0; i < count; i++) {
        vel[0] = FIXED(RngRange(-50, 50));
        vel[1] = -(RngNext() & 0x7F000);
        vel[2] = FIXED(RngRange(-50, 50));
        node = ParticleSpawn(
            slot, ent->matrix.t, vel, PARTICLE_LOOP | PARTICLE_FADE_END);
        if (node != NULL) {
            node->delay = RngNext() & 3;
            node->color.c.life = 0x78;
            node->color.c.r = RngRange(0x6E, 0x8C);
            node->color.c.g = RngRange(0x6E, 0x8C);
            node->color.c.b = RngRange(0x6E, 0x8C);
            node->color.c.step[0] = -4;
            node->color.c.step[1] = -4;
            node->color.c.step[2] = -4;
            node->accelY = 0x4000;
            if (RngNext() & 1) {
                node->spinZ = 0x1C7;
            } else {
                node->spinZ = -0x1C7;
            }
            node->scaleStep = (RngNext() & 7) + 8;
            node->sprite->scale = 0x40;
        }
    }
}

// Native 44.
void NativeNop(ScriptCtx* ctx) {}

// Native 45, in Wex's warp sequence: puts the owner at the exit of the warp
// vars.warpId (a TRIG spawn point of class TELEPORT, TELEPORT_EXIT_*, with that
// id) and leaves in warpId whether Wex comes out facing right, or 0 when there
// is none.
void NativeWarpToDestination(ScriptCtx* ctx) {
    SpawnPoint* node;
    EntityData* data;
    s32 id;

    if (g_SpawnPoints == NULL) {
        return;
    }
    node = g_SpawnPoints->head;
    id = g_ScriptGlobals.vars.warpId;
    for (; node != NULL; node = node->next) {
        if (node->classId == ACTOR_CLASS_TELEPORT &&
            (node->variant == TELEPORT_EXIT_LEFT ||
             node->variant == TELEPORT_EXIT_RIGHT) &&
            node->id == id) {
            data = ctx->entity->data;
            PathPlace(
                &data->pathState, node->pathIndex, node->point, node->step);
            CameraPathUpdate(data, &g_CameraPose, CAMERA_PATH_SNAP);
            g_ScriptGlobals.vars.warpId = node->variant - TELEPORT_EXIT_LEFT;
            return;
        }
    }
    g_ScriptGlobals.vars.warpId = 0;
}

// Native 46: one particle of SHEET_DARK_GLOW, flat, within 200 of the owner in
// x and z (s_LastParticle), with the velocity s_DarkGlowVelocity, always 0.
void NativeDarkGlow(ScriptCtx* ctx) {
    s32 pos[3];
    Entity* ent = ctx->entity;
    Particle* node;

    pos[0] = ent->matrix.t[0] + FIXED(RngBelow(400) - 200);
    pos[1] = ent->matrix.t[1];
    pos[2] = ent->matrix.t[2] + FIXED(RngBelow(400) - 200);
    node =
        ParticleSpawn(SHEET_DARK_GLOW, pos, s_DarkGlowVelocity, PARTICLE_LOOP);
    s_LastParticle = node;
    if (node != NULL) {
        node->color.c.step[0] = -2;
        node->color.c.life = 0x40;
        s_LastParticle->color.c.step[1] = -2;
        s_LastParticle->color.c.step[2] = -2;
        s_LastParticle->rotX = -0x400;
        s_LastParticle->sprite->scale = (RngNext() & 0xFF) + 0x1CC;
    }
}

// One piece of TextBoxDraw's frame: `frame` at the position already in
// `prim` plus the frame's offset, linked at OT entry `otz`.
void TextBoxPieceDraw(POLY_FT4* prim, SpriteFrame* frame, s32 otz) {
    u32* ot;

    prim->x0 += frame->x0;
    prim->x1 = prim->x0 + frame->u1 - frame->u0;
    prim->x2 = prim->x0;
    prim->x3 = prim->x0 + frame->u1 - frame->u0;
    prim->y0 += frame->y0;
    prim->y1 = prim->y0;
    prim->y2 = prim->y0 + frame->v1 - frame->v0;
    prim->y3 = prim->y0 + frame->v1 - frame->v0;
    setRGBC0(prim, 0x2D000000);
    copyUV0Clut(prim, frame);
    copyUV1TPage(prim, frame);
    prim->v1 = frame->v0;
    prim->u2 = frame->u0;
    prim->v2 = frame->v1;
    copyUV3(prim, &frame->u1);
    ot = g_CurOt;
    prim->tag = ot[otz] | 0x09000000;
    ot[otz] = (u32)prim & 0xFFFFFF;
}

// The box the pause menu and the help texts draw their text in: a frame from
// SHEET_TEXT_BOX_FRAME (a 3x3 grid of nine frames: the corners, an edge piece
// every 8 pixels, the middle unused) around a black quad, with the first frame
// of SHEET_TEXT_BOX_FIGURE over its bottom left for TEXT_BOX_FIGURE, at OT
// entry 1 (TEXT_BOX_FRONT) or 2.
void TextBoxDraw(s32 x, s32 y, s32 w, s32 h, s32 flags) {
    SpriteSheet* sheet;
    SpriteFrame* frames;
    POLY_FT4* prim;
    POLY_FT4* buf;
    TextBoxShade* shade;
    DR_TPAGE* mode;
    u32* ot;
    u32* ot2;
    s32 otz;
    s32 i;

    otz = 1;
    if (!(flags & TEXT_BOX_FRONT)) {
        otz = 2;
    }
    sheet = g_SpriteTable[SHEET_TEXT_BOX_FRAME].sheet;
    if (sheet == NULL) {
        return;
    }
    frames = sheet->frames;
    if (sheet->frameCount < 9) {
        return;
    }
    buf = prim = HeapAlloc(
        ((((w + 7) >> 3) + ((h + 7) >> 3)) * 2 + 1) * sizeof(POLY_FT4) +
        sizeof(TextBoxShade));
    if (prim == NULL) {
        return;
    }
    HeapFreeDeferred(buf);
    prim->x0 = x;
    prim->y0 = y;
    prim++;
    TextBoxPieceDraw(buf, &frames[0], otz);
    prim->x0 = x + w;
    prim->y0 = y;
    TextBoxPieceDraw(prim++, &frames[2], otz);
    prim->x0 = x;
    prim->y0 = y + h;
    TextBoxPieceDraw(prim++, &frames[6], otz);
    prim->x0 = x + w;
    prim->y0 = y + h;
    TextBoxPieceDraw(prim++, &frames[8], otz);
    for (i = 8; i < w; i += 8) {
        prim->x0 = x + i;
        prim->y0 = y;
        TextBoxPieceDraw(prim++, &frames[1], otz);
        prim->x0 = x + i;
        prim->y0 = y + h;
        TextBoxPieceDraw(prim++, &frames[7], otz);
    }
    for (i = 8; i < h; i += 8) {
        prim->x0 = x;
        prim->y0 = y + i;
        TextBoxPieceDraw(prim++, &frames[3], otz);
        prim->x0 = x + w;
        prim->y0 = y + i;
        TextBoxPieceDraw(prim++, &frames[5], otz);
    }
    if (flags & TEXT_BOX_FIGURE) {
        sheet = g_SpriteTable[SHEET_TEXT_BOX_FIGURE].sheet;
        if (sheet == NULL || sheet->frameCount <= 0) {
            return;
        }
        prim->x0 = x;
        prim->y0 = y + h + 1;
        TextBoxPieceDraw(prim++, &sheet->frames[0], otz);
    }
    frames = g_SpriteTable[SHEET_TEXT_BOX_FRAME].sheet->frames;
    shade = (TextBoxShade*)prim;
    shade->poly.x0 = frames->x0 + x;
    shade->poly.y0 = frames->y0 + y;
    shade->poly.x1 = x + w - frames->x0;
    shade->poly.y1 = frames->y0 + y;
    shade->poly.x2 = frames->x0 + x;
    shade->poly.y2 = y + h - frames->y0;
    shade->poly.x3 = x + w - frames->x0;
    shade->poly.y3 = y + h - frames->y0;
    shade->poly.r0 = 0;
    shade->poly.g0 = 0;
    shade->poly.b0 = 0;
    shade->poly.code = 0x28;
    ot = g_CurOt;
    shade->poly.tag = ot[otz] | 0x05000000;
    ot[otz] = (u32)&shade->poly & 0xFFFFFF;
    mode = &shade->mode;
    setlen(mode, 1);
    mode->code[0] = 0xE1000640;
    ot2 = g_CurOt;
    mode->tag = ot2[otz] | (mode->tag & 0xFF000000);
    ot2[otz] = (u32)mode & 0xFFFFFF;
}

// Native 47 (the HELP class's): TextBoxDraw at (register 4, register 5),
// size register 6 by register 7.
void NativeTextBoxDraw(ScriptCtx* ctx) {
    s32 x = ctx->regs[4];
    s32 y = ctx->regs[5];
    s32 w = ctx->regs[6];
    s32 h = ctx->regs[7];

    TextBoxDraw(x, y, w, h, TEXT_BOX_FIGURE);
}

// Native 51: register 4 becomes the path distance of the TRIG spawn point of
// class register 4, variant register 5 and id register 6, or -1.
void NativeSpawnPointDistance(ScriptCtx* ctx) {
    PathState state;
    SpawnPoint* node;
    s32 classId = ctx->regs[4];
    s32 variant = ctx->regs[5];
    EntityData* data = ctx->entity->data;
    s32 id;

    ctx->regs[4] = -1;
    id = ctx->regs[6];
    if (g_SpawnPoints != NULL) {
        for (node = g_SpawnPoints->head; node != NULL; node = node->next) {
            if (node->classId == classId && node->variant == variant &&
                node->id == id) {
                PathStateCopy(&data->pathState, &state);
                PathPlace(&state, node->pathIndex, node->point, node->step);
                ctx->regs[4] = state.distance;
                return;
            }
        }
    }
}

// Native 52, the results screen's: register 5 becomes ResultsScreenStep's
// answer to step register 4.
void NativeResultsScreen(ScriptCtx* ctx) {
    Entity* ent;

    ent = ctx->entity;
    ctx->regs[5] = ResultsScreenStep(ctx->regs[4], ent, ent->data);
}

// Native 53, the continue and game over screen's, as native 52 with
// ContinueScreenStep.
void NativeContinueScreen(ScriptCtx* ctx) {
    Entity* ent;

    ent = ctx->entity;
    ctx->regs[5] = ContinueScreenStep(ctx->regs[4], ent, ent->data);
}

// Native 54: the owner's target becomes the entity spawned from the TRIG spawn
// point of class register 4, variant register 5 and id register 6, or none.
void NativeTargetSpawnPoint(ScriptCtx* ctx) {
    SpawnPoint* node;
    EntityData* targetData;
    EntityData* data = ctx->entity->data;
    s32 classId = ctx->regs[4];
    s32 variant = ctx->regs[5];
    s32 id = ctx->regs[6];

    data->target.entity = NULL;
    if (g_SpawnPoints != NULL) {
        for (node = g_SpawnPoints->head; node != NULL; node = node->next) {
            if (node->classId == classId && node->variant == variant &&
                node->id == id && node->entity != NULL) {
                targetData = node->entity->data;
                data->target.entity = node->entity;
                data->target.generation = targetData->generation;
                data->props.targetTimer = data->props.targetPeriod;
                PathStateMeasure(
                    &data->pathState, &targetData->pathState, &data->target);
                return;
            }
        }
    }
}

#define SCRIPT_NATIVE_COUNT 55

static void (*s_ScriptNatives[SCRIPT_NATIVE_COUNT])(ScriptCtx*) = {
    NativeTiltOnContact,
    NativeTiltSettle,
    RigBeamStateInit,
    RigBeamStateUpdate,
    RigBeamOnHitGrab,
    RigBeamReleaseHeld,
    NativeSaveCheckpoint,
    NativeSolidFlat,
    NativeSolidFlatLaunch,
    func_8002CC6C,
    NativeSolidDome,
    NativeContactSolidFlat,
    NativeCameraQuake,
    NativeImpactEffect,
    NativeWeaponSelect,
    WeaponFire,
    NativeRollDownSlope,
    NativeAimAtTarget,
    NativeCopyTransform,
    NativeParticleRing,
    NativeCameraShake,
    NativeScreenFlashBlue,
    NativeSparks,
    NativeRingShot,
    NativePullContactToCenter,
    NativeParticlesAtContact,
    NativeLiftContact,
    NativeBubble,
    func_8002CCD4,
    NativeGlowShot,
    NativeFlameJet,
    NativeLightCone,
    NativeSpinAsWheel,
    NativeMeasureSlope,
    NativeRing,
    NativeTextPrint,
    NativeTextPrintNumber,
    NativePlaceAtPoint,
    NativeRunPointHandler,
    NativeOscillate,
    NativeOrbitTarget,
    NativeParticle,
    NativeCdMusicPlay,
    NativeParticlesThrownUp,
    NativeNop,
    NativeWarpToDestination,
    NativeDarkGlow,
    NativeTextBoxDraw,
    NativeTextQueue,
    NativeTextWidth,
    NativePlaceAtBox,
    NativeSpawnPointDistance,
    NativeResultsScreen,
    NativeContinueScreen,
    NativeTargetSpawnPoint};

// Script op 0x3E (ScriptOpCallNative): calls native `index`; a bad index only
// counts in g_ErrorCount.
void ScriptNativeDispatch(ScriptCtx* ctx, s32 index) {
    if (index < 0 || index >= SCRIPT_NATIVE_COUNT) {
        g_ErrorCount++;
        return;
    }
    s_ScriptNatives[index](ctx);
}
