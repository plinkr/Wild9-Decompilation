// SPDX-License-Identifier: AGPL-3.0-or-later
// The entity_point module (PointNone to EntityListsRunPoints): see
// entity_point.h.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "gte.h"
#include "actor.h"
#include "camera.h"
#include "frame.h"
#include "particle.h"
#include "path.h"
#include "rng.h"
#include "script.h"
#include "script_native.h"
#include "sprite.h"
#include "sprite_table.h"
#include "entity_point.h"
#include "sound.h"
#include "particle_fx.h"

// By EntityPoint.id. A point with PointNone only marks a place, for scripts
// (ScriptOpIfPoint, NativePlaceAtPoint) or code to look up.
PointHandler g_PointHandlers[POINT_HANDLER_COUNT] = {
    PointNone,               // 0x00
    PointExplosion,          // 0x01
    PointFootstep,           // 0x02
    PointWhitePuff,          // 0x03
    PointGreenBurst,         // 0x04
    PointBeastStep,          // 0x05
    PointFootstep,           // 0x06
    PointNone,               // 0x07
    PointNone,               // 0x08
    PointRigBeamSpark,       // 0x09
    func_8004D590,           // 0x0A
    PointFireMissile,        // 0x0B
    PointExhaust,            // 0x0C
    PointDustSparse,         // 0x0D
    PointPuffRising,         // 0x0E
    PointExplosionRising,    // 0x0F
    PointPuffFalling,        // 0x10
    PointDust,               // 0x11
    PointFireball,           // 0x12
    func_8004DADC,           // 0x13
    PointExhaust,            // 0x14
    PointNone,               // 0x15
    PointBurstSmall,         // 0x16
    PointBurstLarge,         // 0x17
    PointNone,               // 0x18
    PointNone,               // 0x19
    PointShakeSmall,         // 0x1A
    PointShakeMedium,        // 0x1B
    PointShakeLarge,         // 0x1C
    PointNone,               // 0x1D
    PointNone,               // 0x1E
    PointBoltStart,          // 0x1F
    PointBoltEnd,            // 0x20
    PointNone,               // 0x21
    PointNone,               // 0x22
    PointRedGlow,            // 0x23
    PointBlueSpark,          // 0x24
    PointSetAnchor,          // 0x25
    PointNone,               // 0x26
    PointGroundBolt,         // 0x27
    PointNone,               // 0x28
    PointGlowFalling,        // 0x29
    PointBoltToPlayerTop,    // 0x2A
    PointBoltToPlayerMiddle, // 0x2B
    PointBoltToPlayerFeet,   // 0x2C
    PointGlowOutward,        // 0x2D
    PointSmokeJet,           // 0x2E
    PointGlowSpray,          // 0x2F
    PointLgmOrbit,           // 0x30
    PointGlowAlongX,         // 0x31
    func_8004E27C,           // 0x32
    func_8004E284,           // 0x33
    func_8004E28C,           // 0x34
    PointNone,               // 0x35
    PointNone,               // 0x36
    PointNone,               // 0x37
    PointNone,               // 0x38
    PointNone,               // 0x39
    PointNone,               // 0x3A
    PointNone,               // 0x3B
    PointNone,               // 0x3C
    PointNone,               // 0x3D
    PointNone,               // 0x3E
    PointNone,               // 0x3F
    PointNone,               // 0x40
    PointNone,               // 0x41
    PointNone,               // 0x42
    PointNone,               // 0x43
    PointNone,               // 0x44
    PointNone,               // 0x45
    PointNone,               // 0x46
    PointNone,               // 0x47
    PointNone,               // 0x48
    PointNone,               // 0x49
    PointNone,               // 0x4A
    PointNone,               // 0x4B
};

static s32 s_LastBeastStep = -1;
static s32 s_LastFootstep = -1;
static EntityPoint* s_BoltStart = NULL;

void PointNone(Entity* ent, EntityData* data, EntityPoint* spot) {}

//! @bug `facing == -1` (left) goes in as the flags, where bit 0x1 is
//! PARTICLE_NO_LIFE, not the SPRITE_FLIP_X that the next handlers set: facing
//! left, the explosion loops in place and its particle is never freed. The same
//! goes for func_8004D590 and PointFireMissile. No clip of the disc has their
//! ids and no script calls NativeRunPointHandler.
void PointExplosion(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];

    vel[2] = 0;
    vel[1] = 0;
    vel[0] = 0;
    ParticleSpawn(SHEET_EXPLOSION, spot->pos, vel, data->props.facing == -1);
}

// A step of class BEAST: one of its four sounds, never the last one again, the
// surface's footstep, a quake and a rumble.
void PointBeastStep(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 index;
    s32 base;
    s32 sound;

    index = RngNext() & 3;
    if (index == s_LastBeastStep) {
        index = (index + 1) & 3;
    }
    s_LastBeastStep = index;
    // A separate `base`: the ROM adds SOUND_FOOTSTEP to the index before the
    // surface's offset.
    base = index + SOUND_FOOTSTEP;
    SfxPlayVoice(index + SOUND_BEAST_STEP, SFX_VOLUME_FULL,
                 SfxPanFromEntity(&data->mainThread), SFX_NOT_POSITIONAL);
    sound = base + g_ScriptGlobals.vars.footstepSurface * 4;
    SfxPlayVoice(sound, SFX_VOLUME_FULL, SfxPanFromEntity(&data->mainThread),
                 SFX_NOT_POSITIONAL);
    if (!(g_ScriptGlobals.vars.levelFlags & LEVEL_FLAG_NO_STEP_QUAKE) &&
        g_QuakeStrength < 0xC0) {
        g_QuakeStrength = 0xC0;
    }
    PadRumbleSmall(0, 8, RngRange(100, 140));
    g_ScriptGlobals.vars.footstepTimer = 2;
}

// One of the four footstep sounds of the surface, never the last one again, and
// a dim puff of smoke, which Karn's chase carries along with the world.
void PointFootstep(Entity* ent, EntityData* data, EntityPoint* spot) {
    ScriptGlobalVars* vars = &g_ScriptGlobals.vars;
    s32 index;
    s32 base;
    s32 sound;
    Particle* node;

    index = RngNext() & 3;
    if (index == s_LastFootstep) {
        index = (index + 1) & 3;
    }
    s_LastFootstep = index;
    // A separate `base`: the ROM adds SOUND_FOOTSTEP to the index before the
    // surface's offset.
    base = index + SOUND_FOOTSTEP;
    sound = base + vars->footstepSurface * 4;
    SfxPlayVoice(sound, SFX_VOLUME_FULL, SfxPanFromEntity(&data->mainThread),
                 SFX_NOT_POSITIONAL);
    node = ParticleCreate(0);
    if (node != NULL) {
        SpriteInit(node->sprite, SHEET_SMOKE_PUFF);
        node->color.c.r = 64;
        node->color.c.g = 64;
        node->color.c.b = 64;
        node->x = spot->pos[0];
        node->y = spot->pos[1];
        node->z = spot->pos[2];
        node->velZ = vars->chaseSpeedZ;
        if (data->props.facing == -1) {
            node->sprite->flags |= SPRITE_FLIP_X;
        }
    }
    // Not through `vars`: the ROM addresses this store on its own.
    g_ScriptGlobals.vars.footstepTimer = 2;
}

void PointWhitePuff(Entity* ent, EntityData* data, EntityPoint* spot) {
    Particle* node = ParticleCreate(0);

    if (node != NULL) {
        SpriteInit(node->sprite, SHEET_WHITE_PUFF);
        node->x = spot->pos[0];
        node->y = spot->pos[1];
        node->z = spot->pos[2];
        if (data->props.facing == -1) {
            node->sprite->flags |= SPRITE_FLIP_X;
        }
    }
}

void PointGreenBurst(Entity* ent, EntityData* data, EntityPoint* spot) {
    Particle* node = ParticleCreate(0);

    if (node != NULL) {
        SpriteInit(node->sprite, SHEET_BURST);
        node->color.c.r = 32;
        node->color.c.b = 32;
        node->x = spot->pos[0];
        node->y = spot->pos[1];
        node->z = spot->pos[2];
        if (data->props.facing == -1) {
            node->sprite->flags |= SPRITE_FLIP_X;
        }
    }
}

// Sparks where the Rig's beam starts, green while Wex swings, red with the red
// beam and blue otherwise. RigBeamStateUpdate sets the timer each frame, so
// they go on for 15 frames after the beam ends.
void PointRigBeamSpark(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    Particle* node;
    EntityData* held;

    if (g_ScriptGlobals.vars.rigSparkTimer != 0) {
        g_ScriptGlobals.vars.rigSparkTimer--;
        if (!(g_LogicFrameCount & 1)) {
            vel[0] = FIXED((RngNext() & 0xF) - 8);
            vel[1] = FIXED(-((RngNext() & 0xF) + 0x10));
            vel[2] = FIXED((RngNext() & 0xF) - 8);
            node = ParticleSpawn(
                7, spot->pos, vel, PARTICLE_LOOP | PARTICLE_FADE_END);
            if (node != NULL) {
                node->color.c.life = 64;
                if (g_RigHeldActor != NULL &&
                    ((held = g_RigHeldActor->data)->props.grabFlags &
                     GRAB_SWING)) {
                    node->color.c.r = 24;
                    node->color.c.g = 48;
                    node->color.c.b = 32;
                } else if (g_ScriptGlobals.vars.rigRedBeam) {
                    node->color.c.r = 48;
                    node->color.c.g = 32;
                    node->color.c.b = 24;
                } else {
                    node->color.c.r = 24;
                    node->color.c.g = 32;
                    node->color.c.b = 48;
                }
                node->color.c.step[0] = -1;
                node->color.c.step[1] = -1;
                node->color.c.step[2] = -1;
            }
        }
    }
}

// The same as PointExplosion.
void func_8004D590(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];

    vel[2] = 0;
    vel[1] = 0;
    vel[0] = 0;
    ParticleSpawn(SHEET_EXPLOSION, spot->pos, vel, data->props.facing == -1);
}

// An explosion and a MISSILE1 actor that faces as the entity does.
void PointFireMissile(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    Entity* missile;
    EntityData* missileData;

    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    ParticleSpawn(SHEET_EXPLOSION, spot->pos, vel, data->props.facing == -1);
    missile = ActorCreate(ACTOR_CLASS_MISSILE1, 1);
    if (missile != NULL) {
        missileData = missile->data;
        PathStateCopy(&data->pathState, &missileData->pathState);
        missileData->pathState.x = spot->pos[0];
        missileData->pathState.y = spot->pos[1];
        missileData->pathState.z = spot->pos[2];
        missileData->props.facing = data->props.facing;
        if (missileData->props.facing == -1) {
            missileData->props.facingAngle = -0x800;
        } else {
            missileData->props.facingAngle = 0;
        }
    }
}

// A glow shot backwards from the way the entity faces, with some spread.
void PointExhaust(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    Particle* node;

    vel[0] = RngRange(-500, 500);
    vel[1] = RngRange(-500, 500);
    vel[2] = 700;
    VectorRotateX(vel, data->props.rot[0].angle);
    VectorRotateY(vel, data->props.facingAngle + data->pathState.angle);
    vel[0] <<= 9;
    vel[1] <<= 9;
    vel[2] <<= 9;
    node = ParticleSpawn(7, spot->pos, vel, PARTICLE_FADE_END);
    if (node != NULL) {
        node->x += FIXED(RngRange(-100, 100));
        node->y += FIXED(RngRange(-100, 100));
        node->z += FIXED(RngRange(-100, 100));
        node->color.c.r = 128;
        node->color.c.g = 128;
        node->color.c.b = 96;
        node->color.c.step[0] = RngRange(-24, -16);
        node->color.c.step[1] = RngRange(-32, -24);
        node->color.c.step[2] = RngRange(-4, -2);
        node->sprite->scale = RngRange(0x1C0, 0x280);
    }
}

void PointDustSparse(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];

    if ((RngNext() & 0xFF) < 0x20) {
        vel[2] = 0;
        vel[1] = 0;
        vel[0] = 0;
        ParticleSpawn(SHEET_DUST, spot->pos, vel, 0);
    }
}

void PointPuffRising(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    Particle* node;

    if ((RngNext() & 0xFF) < 0x40) {
        vel[0] = 0;
        // One bit, not a range: the speed is 0x20000 or 0x40000.
        vel[1] = -0x20000 - (RngNext() & 0x20000);
        vel[2] = 0;
        node = ParticleSpawn(SHEET_WHITE_PUFF, spot->pos, vel, 0);
        if (node != NULL) {
            node->color.c.step[0] = -8;
            node->color.c.step[1] = -8;
            node->color.c.step[2] = -8;
            node->accelX = -FIXED(RngRange(0, 8));
        }
    }
}

void PointExplosionRising(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    Particle* node;

    if ((RngNext() & 0xFF) < 0x80) {
        vel[0] = 0;
        vel[1] = (RngNext() & 0x7F000) - 0xC0000;
        vel[2] = 0;
        node = ParticleSpawn(SHEET_EXPLOSION, spot->pos, vel, 0);
        if (node != NULL) {
            node->accelY = 0x4000;
            node->color.c.r = 128 - (RngNext() & 0x1F);
            node->color.c.g = 128 - (RngNext() & 0x1F);
            node->color.c.b = 128 - (RngNext() & 0x1F);
            node->color.c.step[0] = -(RngNext() & 7);
            node->color.c.step[1] = -8 - (RngNext() & 7);
            node->color.c.step[2] = -(RngNext() & 7);
        }
    }
}

void PointPuffFalling(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    Particle* node;

    if ((RngNext() & 3) == 0) {
        vel[0] = 0;
        vel[1] = 0;
        vel[2] = 0;
        node = ParticleSpawn(SHEET_WHITE_PUFF, spot->pos, vel, 0);
        if (node != NULL) {
            node->accelY = 0x4000;
            node->accelX = -FIXED(RngRange(0, 8));
        }
    }
}

void PointDust(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];

    if ((RngNext() & 3) == 0) {
        vel[0] = 0;
        vel[1] = 0;
        vel[2] = 0;
        ParticleSpawn(SHEET_DUST, spot->pos, vel, 0);
    }
}

void PointFireball(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];

    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    ParticleSpawn(SHEET_FIREBALL, spot->pos, vel, 0);
}

// The same as PointExhaust.
void func_8004DADC(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    Particle* node;

    vel[0] = RngRange(-500, 500);
    vel[1] = RngRange(-500, 500);
    vel[2] = 700;
    VectorRotateX(vel, data->props.rot[0].angle);
    VectorRotateY(vel, data->props.facingAngle + data->pathState.angle);
    vel[0] <<= 9;
    vel[1] <<= 9;
    vel[2] <<= 9;
    node = ParticleSpawn(7, spot->pos, vel, PARTICLE_FADE_END);
    if (node != NULL) {
        node->x += FIXED(RngRange(-100, 100));
        node->y += FIXED(RngRange(-100, 100));
        node->z += FIXED(RngRange(-100, 100));
        node->color.c.r = 128;
        node->color.c.g = 128;
        node->color.c.b = 96;
        node->color.c.step[0] = RngRange(-24, -16);
        node->color.c.step[1] = RngRange(-32, -24);
        node->color.c.step[2] = RngRange(-4, -2);
        node->sprite->scale = RngRange(0x1C0, 0x280);
    }
}

// Explosions thrown around, up or down, from the entity's origin, not from the
// point.
void PointBurstSmall(Entity* ent, EntityData* data, EntityPoint* spot) {
    // Locals: the ROM keeps both constants in saved registers across the loop.
    s32 count = 6;
    s32 slot = SHEET_EXPLOSION;
    s32 vel[3];
    Particle* node;
    s32 i;

    for (i = 0; i < count; i++) {
        vel[0] = FIXED(RngRange(-100, 100));
        vel[1] = (RngNext() & 0x7F000) - 0x40000;
        vel[2] = FIXED(RngRange(-100, 100));
        node = ParticleSpawn(slot, ent->matrix.t, vel, 0);
        if (node != NULL) {
            node->color.c.r = RngRange(64, 128);
            node->color.c.g = RngRange(64, 128);
            node->color.c.b = RngRange(64, 128);
            node->color.c.step[0] = 0;
            node->color.c.step[1] = 0;
            node->color.c.step[2] = 0;
            node->accelY = 0x4000;
            node->sprite->scale = RngRange(0x200, 0x280);
        }
    }
}

void PointBurstLarge(Entity* ent, EntityData* data, EntityPoint* spot) {
    // Locals: the ROM keeps both constants in saved registers across the loop.
    s32 count = 12;
    s32 slot = SHEET_EXPLOSION;
    s32 vel[3];
    Particle* node;
    s32 i;

    for (i = 0; i < count; i++) {
        vel[0] = FIXED(RngRange(-100, 100));
        vel[1] = (RngNext() & 0x7F000) - 0x40000;
        vel[2] = FIXED(RngRange(-100, 100));
        node = ParticleSpawn(slot, ent->matrix.t, vel, 0);
        if (node != NULL) {
            node->color.c.r = RngRange(64, 128);
            node->color.c.g = RngRange(64, 128);
            node->color.c.b = RngRange(64, 128);
            node->color.c.step[0] = 0;
            node->color.c.step[1] = 0;
            node->color.c.step[2] = 0;
            node->accelY = 0x4000;
            node->sprite->scale = RngRange(0x200, 0x280);
        }
    }
}

void PointShakeSmall(Entity* ent, EntityData* data, EntityPoint* spot) {
    CameraShakeRequest(spot->pos, -250, 1);
}

void PointShakeMedium(Entity* ent, EntityData* data, EntityPoint* spot) {
    CameraShakeRequest(spot->pos, -500, 1);
}

void PointShakeLarge(Entity* ent, EntityData* data, EntityPoint* spot) {
    CameraShakeRequest(spot->pos, -750, 1);
}

//! @bug It keeps the address of the point, not its position, and nothing else
//! clears it: unless PointBoltEnd runs later in the same frame, that one reads
//! whatever point is there by then.
void PointBoltStart(Entity* ent, EntityData* data, EntityPoint* spot) {
    s_BoltStart = spot;
}

// A bolt of three strips from the point PointBoltStart kept.
void PointBoltEnd(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 i;

    if (s_BoltStart != NULL) {
        for (i = 0; i < 2; i++) {
            BoltStripDraw(s_BoltStart->pos, spot->pos, &g_BoltStrips[0]);
        }
        BoltStripDraw(s_BoltStart->pos, spot->pos, &g_BoltStrips[1]);
        s_BoltStart = NULL;
    }
}

void PointRedGlow(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    Particle* node;

    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    node = ParticleSpawn(7, spot->pos, vel, PARTICLE_FADE_END);
    if (node != NULL) {
        node->color.c.r = 128;
        node->color.c.g = 64;
        node->color.c.b = 64;
        node->color.c.step[0] = -16;
        node->color.c.step[1] = -16;
        node->color.c.step[2] = -16;
    }
}

// A spark like those of BoltEmitSpark, but blue, and thrown to the sides too.
void PointBlueSpark(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    Particle* node;

    if ((RngNext() & 0xF) == 0) {
        vel[0] = FIXED((RngNext() & 0x7F) - 0x40);
        vel[1] = FIXED(-((RngNext() & 0x7F) + 0x80));
        vel[2] = FIXED((RngNext() & 0x7F) - 0x40);
        node = ParticleSpawn(
            SHEET_SPARK, spot->pos, vel, PARTICLE_LOOP | PARTICLE_FADE_END);
        if (node != NULL) {
            node->color.c.life = 30;
            node->color.c.r = 128;
            node->color.c.g = 128;
            node->color.c.b = 255;
            node->color.c.step[0] = -8;
            node->color.c.step[1] = -8;
            node->color.c.step[2] = -16;
            node->accelY = 0x10000;
        }
    }
}

// Replaces the anchor EntityPropsTick sets each frame.
void PointSetAnchor(Entity* ent, EntityData* data, EntityPoint* spot) {
    data->props.anchor[0] = spot->pos[0];
    data->props.anchor[1] = spot->pos[1];
    data->props.anchor[2] = spot->pos[2];
}

// A bolt from the point to the ground PROPGUY_VAR_BOLT_DISTANCE ahead of the
// entity, with attack boxes along it (BoltAddAttackBoxes), a flash at the point
// and some at the ground.
void PointGroundBolt(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    s32 to[3];
    PathState state;
    Particle* node;

    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    node = ParticleSpawn(
        SHEET_BOLT_FLASH, spot->pos, vel, PARTICLE_LOOP | PARTICLE_FADE_END);
    if (node != NULL) {
        node->color.c.life = 4;
        node->color.c.r = 128;
        node->color.c.g = 128;
        node->color.c.b = 128;
        node->color.c.step[0] = -32;
        node->color.c.step[1] = -32;
        node->color.c.step[2] = -32;
    }
    //! @bug PathStateCopy leaves `height` unset: if the move reaches a link,
    //! PathTakeLink tests that garbage against the height of the link.
    PathStateCopy(&data->pathState, &state);
    PathMove(&state,
             (s16)g_SinCosTable[data->props.facingAngle & 0xFFF] *
                 data->unk160[PROPGUY_VAR_BOLT_DISTANCE],
             0);
    to[0] = state.pathX;
    to[1] = state.groundY;
    to[2] = state.pathZ;
    BoltInit(&g_Bolt, spot->pos, to);
    BoltUpdateDraw(&g_Bolt, spot->pos, to);
    BoltAddAttackBoxes(&g_Bolt, data);
    if ((RngNext() & 3) == 0) {
        node = ParticleSpawn(
            SHEET_BOLT_IMPACT, to, vel, PARTICLE_LOOP | PARTICLE_FADE_END);
        if (node != NULL) {
            node->color.c.life = 15;
            node->scaleStep = 0x40;
            node->color.c.r = 128;
            node->color.c.g = 128;
            node->color.c.b = 128;
            node->color.c.step[0] = -8;
            node->color.c.step[1] = -8;
            node->color.c.step[2] = -8;
            node->rotY = state.angle + 0x400;
            node->sprite->flags |= SPRITE_ORIENTED;
            node->sprite->scale = RngRange(0x40, 0x200);
        }
    }
}

// Empty functions of their own, not PointNone, for ids 0x32 to 0x34, which no
// clip of the disc has.
void func_8004E27C(Entity* ent, EntityData* data, EntityPoint* spot) {}

void func_8004E284(Entity* ent, EntityData* data, EntityPoint* spot) {}

void func_8004E28C(Entity* ent, EntityData* data, EntityPoint* spot) {}

// A dim glow that sinks and drifts back along the path.
void PointGlowFalling(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    Particle* node;

    if (!(g_LogicFrameCount & 1)) {
        vel[0] = FIXED((RngNext() & 0xF) - 8);
        vel[1] = FIXED((RngNext() & 0xF) + 0x10);
        vel[2] = FIXED((RngNext() & 0xF) - 8) + 0x18000;
        VectorRotateY(vel, data->pathState.angle);
        node =
            ParticleSpawn(7, spot->pos, vel, PARTICLE_LOOP | PARTICLE_FADE_END);
        if (node != NULL) {
            node->color.c.life = 64;
            node->color.c.r = 32;
            node->color.c.g = 48;
            node->color.c.b = 32;
            node->color.c.step[0] = -1;
            node->color.c.step[1] = -1;
            node->color.c.step[2] = -1;
            node->sprite->scale = RngRange(0x100, 0x200);
        }
    }
}

void PointBoltToPlayerTop(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 to[3];

    if (g_PlayerData != NULL) {
        to[0] = g_PlayerData->pathState.x;
        to[1] = g_PlayerData->pathState.y - FIXED(g_PlayerData->props.height);
        to[2] = g_PlayerData->pathState.z;
        BoltInit(&g_Bolt, spot->pos, to);
        BoltUpdateDraw(&g_Bolt, spot->pos, to);
    }
}

void PointBoltToPlayerMiddle(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 to[3];

    if (g_PlayerData != NULL) {
        to[0] = g_PlayerData->pathState.x;
        to[1] = g_PlayerData->pathState.y - (g_PlayerData->props.height << 11);
        to[2] = g_PlayerData->pathState.z;
        BoltInit(&g_Bolt, spot->pos, to);
        BoltUpdateDraw(&g_Bolt, spot->pos, to);
    }
}

void PointBoltToPlayerFeet(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 to[3];

    if (g_PlayerData != NULL) {
        to[0] = g_PlayerData->pathState.x;
        to[1] = g_PlayerData->pathState.y;
        to[2] = g_PlayerData->pathState.z;
        BoltInit(&g_Bolt, spot->pos, to);
        BoltUpdateDraw(&g_Bolt, spot->pos, to);
    }
}

// PointGlowFalling, but away from the entity.
void PointGlowOutward(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    Particle* node;

    if (!(g_LogicFrameCount & 1)) {
        vel[0] = (spot->pos[0] - data->pathState.x) >> 5;
        vel[2] = (spot->pos[2] - data->pathState.z) >> 5;
        vel[1] = FIXED((RngNext() & 0xF) + 0x10);
        node =
            ParticleSpawn(7, spot->pos, vel, PARTICLE_LOOP | PARTICLE_FADE_END);
        if (node != NULL) {
            node->color.c.life = 64;
            node->color.c.r = 32;
            node->color.c.g = 48;
            node->color.c.b = 32;
            node->color.c.step[0] = -1;
            node->color.c.step[1] = -1;
            node->color.c.step[2] = -1;
            node->sprite->scale = RngRange(0x100, 0x200);
        }
    }
}

// Yellowish smoke shot down and forward (the entity's -z).
void PointSmokeJet(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    SVECTOR dir;
    s32 angle;
    Particle* node;

    if (!(g_LogicFrameCount & 1)) {
        angle = RngRange(-0xC0, 0xC0) + 0x100;
        dir.vx = 0;
        dir.vy = (SINE(angle & 0xFFF) * 75) >> 11;
        dir.vz = (-((s16)g_SinCosTable[angle & 0xFFF] * 150) >> 12) +
                 (RngNext() & 0x1F);
        gte_SetRotMatrix(&ent->matrix);
        gte_ldv0(&dir);
        gte_rtv0();
        gte_stlvnl(vel);
        vel[0] <<= 11;
        vel[1] <<= 11;
        vel[2] <<= 11;
        node = ParticleSpawn(SHEET_SMOKE_PUFF, spot->pos, vel, 0);
        if (node != NULL) {
            node->color.c.life = 30;
            node->color.c.b = 0;
            node->sprite->scale = RngRange(0x166, 0x200);
        }
    }
}

void PointGlowSpray(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    Particle* node;

    if (!(g_LogicFrameCount & 1)) {
        vel[0] = FIXED((RngNext() & 0xFF) - 0x80);
        vel[2] = FIXED((RngNext() & 0xFF) - 0x80);
        vel[1] = FIXED(-(RngNext() & 0x7F));
        node =
            ParticleSpawn(7, spot->pos, vel, PARTICLE_LOOP | PARTICLE_FADE_END);
        if (node != NULL) {
            node->color.c.life = 64;
            node->color.c.r = 96;
            node->color.c.g = 128;
            node->color.c.b = 96;
            node->color.c.step[0] = -8;
            node->color.c.step[1] = -8;
            node->color.c.step[2] = -8;
            node->accelY = 0x8000;
            node->sprite->scale = RngRange(0x100, 0x200);
        }
    }
}

void PointGlowAlongX(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    Particle* node;

    if (!(g_LogicFrameCount & 1)) {
        vel[0] = 0x64000;
        vel[1] = 0;
        vel[2] = 0;
        node =
            ParticleSpawn(7, spot->pos, vel, PARTICLE_LOOP | PARTICLE_FADE_END);
        if (node != NULL) {
            node->color.c.life = 64;
            node->color.c.r = 32;
            node->color.c.g = 48;
            node->color.c.b = 32;
            node->color.c.step[0] = -1;
            node->color.c.step[1] = -1;
            node->color.c.step[2] = -1;
            node->sprite->scale = RngRange(0x100, 0x200);
        }
    }
}

// A little green man that circles the point, drawn anew each frame.
void PointLgmOrbit(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    s32 pos[3];
    s32 angle;
    s32 sinCos;
    Particle* node;

    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    // The phase comes from the address of the point, 0x10 bytes apart from the
    // next: neighbours are half a turn apart and circle in opposite ways.
    angle = (((s32)spot << 1) >> 2) + g_LogicFrameCount;
    if ((s32)spot & 0x10) {
        angle = -angle;
    }
    sinCos = g_SinCosTable[(angle << 8) & 0xF00];
    pos[0] = spot->pos[0] + (sinCos >> 16) * 45;
    pos[1] = spot->pos[1] + (s16)sinCos * 45;
    pos[2] = spot->pos[2];
    node = ParticleSpawn(SHEET_LGM, pos, vel, PARTICLE_LOOP);
    if (node != NULL) {
        node->color.c.life = 1;
        node->sprite->scale = 0x180;
        node->rotZ = angle << 7;
    }
}

// Skips the entities that the script runner has not reached yet, such as a
// missile that PointFireMissile has just created.
void EntityListsRunPoints(void) {
    Entity* ent;
    EntityData* data;
    EntityPoint* spot;
    s32 i;
    s32 list;

    for (list = 0; list < ENTITY_LIST_COUNT; list++) {
        for (ent = g_EntityLists[list]; ent != NULL; ent = ent->next) {
            data = ent->data;
            if (data->flags.half[0] & ENTITY_NEW) {
                continue;
            }
            if (!(data->props.flags & PROPS_POINTS)) {
                continue;
            }
            spot = data->points;
            for (i = 0; i < data->boxCounts[BOX_POINTS]; spot++, i++) {
                if (spot->id < POINT_HANDLER_COUNT) {
                    g_PointHandlers[spot->id](ent, data, spot);
                }
            }
        }
    }
}
