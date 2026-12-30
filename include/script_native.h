// SPDX-License-Identifier: AGPL-3.0-or-later

// The script_native module (src/game/script_native.c): the natives script op
// 0x3E calls through s_ScriptNatives (ScriptNativeDispatch), with what they
// need: the Rig's beam and grabber (natives 2 to 5), Wex's weapons
// (WeaponSelect, WeaponFire), the particle emitter (ParticleEmit, the
// parameter numbers EMIT_*), the light cone and the text box (TextBoxDraw,
// which the pause menu draws too). EntityPointersClear forgets the entity
// pointers a level reload would leave dangling. RigBeamOnHitGrab sets
// g_RigHeldActor to the actor the beam grabs; RigBeamReleaseHeld,
// RigBeamStateInit and EntityPointersClear clear it. g_CheckpointPath,
// g_CheckpointPoint and g_CheckpointStep are where Wex comes back to life.

#ifndef WILD9_SCRIPT_NATIVE_H
#define WILD9_SCRIPT_NATIVE_H

#include "types.h"
#include "decomp.h"

// Indices of EntityData.unk160 by class; a class's scripts read and write it as
// entity variables 0x43 to 0x4E.

// WEAPON_GRABBER, the Rig's beam, while it holds an actor (RigCarrySpring; Wild
// 9 Recomp's wild9_riglock_plugin.c, W9_RIG_SWING to W9_RIG_SWING_TARGET). The
// angles are round the beam's origin, 4096 a turn.
enum {
    RIG_VAR_SWING = 0,       // how far the held actor turns this frame
    RIG_VAR_HELD_ANGLE = 1,  // where it is; nothing found reads it
    RIG_VAR_SWING_MAX = 2,   // the most RIG_VAR_SWING is steered to
    RIG_VAR_SWING_ACCEL = 3, // the most it changes in a frame
    RIG_VAR_SWING_AIM = 4    // where the actor is steered to
};

// WEX. The rest are his scripts' own.
enum {
    WEX_VAR_WEAPON = 0, // index in g_Weapons
    // 0 when the beam is ready, minus the frames it has been out, or the frames
    // left before the button, if held on, can bring it out.
    WEX_VAR_BEAM_TIMER = 1,
    WEX_VAR_FLAGS = 3, // KARN and BOAT set some; 0x20 ignores hits
    // Set by the grabber. With the beam out, 1 lets the D-pad walk him; while
    // he hangs from it, the way he swings: -1 left, 1 right.
    WEX_VAR_RIG_MOVE = 8,
    // 0x10 from the crates, BATTERY and KEYBLUE he walks into; they slide while
    // his push sets 0x1.
    WEX_VAR_PUSH = 10
};

// GEAR, the only target the scripts give native 40: its radius.
enum { GEAR_VAR_RADIUS = 0 };

// Only scripts use the words below: a class's own script, and those of the
// classes that meet it. The flags of GEARGUY and MIDBOSS start as their
// SpawnPoint.id.

// BEAST, GOODBIKE and HENRY: 0x1 while Wex rides it, set as he touches it.
// BEAST also has 0x4 once it is dead, which kills him.
enum { MOUNT_VAR_FLAGS = 0 };

enum { GEARGUY_VAR_FLAGS = 0 };

enum { MIDBOSS_VAR_FLAGS = 0 };

// 0x4 while it closes on who touches it.
enum { HAND_VAR_FLAGS = 0 };

enum {
    BLASTARM_VAR_FLAGS = 0, // 0x1 while its lever moves it: GRUNTB runs
    BLASTARM_VAR_BLOW = 1   // frames left of its blow, from 5
};

// The id of the EntityPoint of its parent (KARN, SNIPER) that it comes out of.
enum { LASER_VAR_POINT = 0 };

// Registers of the grabber's main thread that hold the beam's state.
enum {
    RIG_REG_STAGE = 4, // RIG_BEAM_*
    RIG_REG_PAD = 5,   // the D-pad bits of the last frame
    // Frames the D-pad stayed released, kept through the next press.
    RIG_REG_PAD_RELEASED = 6,
    RIG_REG_PAD_HELD = 7, // frames the same bits have been held
    RIG_REG_ANGLE = 8,    // the beam's; it turns toward the D-pad's aim
    RIG_REG_TURN_SPEED = 9,
    RIG_REG_WOBBLE = 10, // phase of the wobble on RIG_VAR_SWING_AIM
    RIG_REG_BRIGHTNESS = 11,
    RIG_REG_BRIGHTNESS_STEP = 12
};

// RIG_REG_STAGE. The grabber's script sets RIG_BEAM_NEW and, to end the beam,
// RIG_BEAM_FADING, and removes the grabber at RIG_BEAM_GONE.
enum {
    RIG_BEAM_NEW = 0,
    RIG_BEAM_OUT = 1,
    RIG_BEAM_NO_GRAB = 2, // out, but grabs nothing; nothing found sets it
    RIG_BEAM_FADING = 3,
    RIG_BEAM_GONE = 4
};

// Values of props.state (script op 0x49) that this module sets or tests.
enum {
    WEX_STATE_SWING = 0xC,      // hanging from the Rig's beam
    WEX_STATE_JUMP = 0x10,      // also once the beam lets go
    STATE_LIFTED = 0x1A,        // by a fan (NativeLiftContact), Wex or another
    WEX_STATE_HANG_EDGE = 0x1B, // from a ledge or solid; SurfaceSlide tests it
    // His script answers with the swing clip and WEX_STATE_SWING.
    WEX_STATE_SWING_START = 0x1F
};

// Variants of class TELEPORT that a warp leads to, by the way Wex comes out.
enum { TELEPORT_EXIT_LEFT = 3, TELEPORT_EXIT_RIGHT = 4 };

// Register 4 of native 40 (NativeOrbitTarget).
enum {
    ORBIT_IS_INSIDE = 0,
    ORBIT_GET_ANGLE = 1, // round the target, from its props.rot[0]
    ORBIT_PLACE = 2      // the owner goes to angle register 5
};

// Sounds of the levels' banks: samples "fart" and "swing2" in W9.CDD.
enum { SOUND_RIG_NO_ENERGY = 0x1, SOUND_RIG_SWING = 0x2 };

// Indices of g_Weapons. The ride levels' two have ammo words of their own
// (vars.homingAmmo and missileAmmo). WEAPON_POKKIT has ammo but no class: the
// script of class POKKIT fires it. Nothing found gives ammo to the last, 5.
enum {
    WEAPON_ANY = -1, // for WeaponSelect: the first with ammo
    WEAPON_MISSILE = 0,
    WEAPON_GRENADE = 1,
    WEAPON_RIDE_HOMING = 2,
    WEAPON_RIDE_MISSILE = 3,
    WEAPON_POKKIT = 4
};

#define WEAPON_COUNT 6

// A weapon Wex fires (g_Weapons, by his WEX_VAR_WEAPON): the class
// WeaponFire spawns and the g_ScriptGlobals word that counts its ammo (0x3D the
// missiles, 0x3E the grenades). `iconV` is the row of the weapon's icon in
// the HUD's icon strip (frame 3 of sprite slot 102), which HudWeaponUpdate
// scrolls to.
typedef struct {
    u8 classId;  /* 0x00 */
    u8 unk1;     /* 0x01 */
    u16 ammoVar; /* 0x02 */
    s32 iconV;   /* 0x04 */
} Weapon;

// The numbers of a particle's parameters: the names of s_ParticleParamNames,
// then EMIT_UPDATE (an s_ParticleUpdates index) to EMIT_ARG. ParticleEmit takes
// EMIT_R to EMIT_NUM from a ParticleEmitter's params; ParticleSetParam and
// ParticleGetParam work on the particle's own fields by the same numbers, and
// NativeParticle on an emitter's.
enum {
    EMIT_R,
    EMIT_G,
    EMIT_B,
    EMIT_RFADE,
    EMIT_GFADE,
    EMIT_BFADE,
    EMIT_X,
    EMIT_Y,
    EMIT_Z,
    EMIT_VX,
    EMIT_VY,
    EMIT_VZ,
    EMIT_AX,
    EMIT_AY,
    EMIT_AZ,
    EMIT_SCALE_ADJ,
    EMIT_LIFESPAN,
    EMIT_ROTX,
    EMIT_ROTY,
    EMIT_ROTZ,
    EMIT_ROTINCX,
    EMIT_ROTINCY,
    EMIT_ROTINCZ,
    EMIT_SCALE,
    EMIT_ANIMSPEED,
    EMIT_LAUNCHVEL,
    EMIT_LAUNCHXROT,
    EMIT_LAUNCHZROT,
    EMIT_CONEXROT,
    EMIT_CONEZROT,
    EMIT_CONESIZE,
    EMIT_NUM,
    EMIT_FLAGS,
    EMIT_ANIM,
    EMIT_PART,
    EMIT_REF,
    EMIT_UPDATE,
    EMIT_ENABLE,
    EMIT_RANDOM,
    EMIT_FRAME_POS,
    EMIT_SPRITE_FLAGS,
    EMIT_ARG
};

// One parameter of a ParticleEmitter: base + RngBelow(range + 1) * step when
// its bit is set in the emitter's `random`, otherwise base.
typedef struct {
    s32 base;  /* 0x0 */
    s32 range; /* 0x4 */
    s32 step;  /* 0x8 */
} ParticleEmitterParam;

// What ParticleEmit spawns, 0x198 bytes: in a class's script data
// (NativeParticle) or in C (s_EndBurstEmitter). params[i] applies when bit i
// of `enable` is set (EMIT_LAUNCHVEL's bit covers the launch, EMIT_CONESIZE's
// the cone) and is random when bit i of `random` is; params[EMIT_NUM] is the
// count. `flags` are ParticleSpawn's, and their EMITTER_ARG_MODE byte says
// what goes in Particle.arg: the entity (EMITTER_ARG_ENTITY, the same bit as
// ParticleSpawn's PARTICLE_PRIORITY), the entity's facing (EMITTER_ARG_FACING:
// its props.rot[1] and path angles plus 0x400), this emitter plus `arg`
// (EMITTER_ARG_EMITTER) or `arg`. `anim` is the sprite slot, `part` and
// `refPoint` the entity's part or frame point to start from (-1 none),
// `update` the s_ParticleUpdates entry and `spriteFlags` the Sprite.flags it
// adds.
typedef struct {
    union {
        ParticleEmitterParam params[32]; /* 0x000 */
        s32 words[32 * 3];               /* 0x000 */
    } u;                                 /* 0x000 */
    u32 flags;                           /* 0x180 */
    s16 anim;                            /* 0x184 */
    s8 part;                             /* 0x186 */
    s8 refPoint;                         /* 0x187 */
    s8 update;                           /* 0x188 */
    u8 spriteFlags;                      /* 0x189 */
    u8 pad18A[0x2];                      /* 0x18A */
    s32 enable;                          /* 0x18C */
    s32 random;                          /* 0x190 */
    s32 arg;                             /* 0x194 */
} ParticleEmitter;

// The number in ParticleEmitter.flags that says what goes in Particle.arg.
#define EMITTER_ARG_MODE 0xFF00
#define EMITTER_ARG_ENTITY 0x100
#define EMITTER_ARG_FACING 0x200
#define EMITTER_ARG_EMITTER 0x300

// Register 4 of native 41 (NativeParticle).
enum {
    // Of sprite slot 7, launched at register 5 along registers 6 and 7
    // (LAUNCH_VELOCITY).
    PARTICLE_CMD_SPAWN = 0,
    PARTICLE_CMD_SET_PARAM = 1,    // register 5 (EMIT_*) of the last particle
    PARTICLE_CMD_GET_PARAM = 2,    // into the register that register 6 names
    PARTICLE_CMD_MOVE_TO_PART = 3, // register 5 of the owner
    PARTICLE_CMD_MOVE_TO_POINT = 4,
    PARTICLE_CMD_EMIT = 5, // from the owner, turned to its facing
    // As SET_PARAM and GET_PARAM, of an emitter: register 5's low byte is the
    // EMIT_*, its top byte which of a param's base, range and step.
    PARTICLE_CMD_SET_FIELD = 6,
    PARTICLE_CMD_GET_FIELD = 7
};

// One of the 12 points LightConeBuild fills (two rings of 6): an SVECTOR,
// which LightConeDraw replaces in place by its projection (GTE SXY and SZ
// words).
typedef union {
    SVECTOR v; /* 0x00 */
    struct {
        s32 sxy; /* 0x00 */
        s32 sz;  /* 0x04 */
    } screen;    /* 0x00 */
} LightConePoint;

// A side of the light cone, 0x2C bytes: the Gouraud quad and its draw mode
// that LightConeQuadDraw fills and links in the ordering table.
typedef struct {
    POLY_G4 poly;   /* 0x00 */
    DR_TPAGE tpage; /* 0x24 */
} LightConeQuad;

// Look of the light cone's sides: the texture page of the draw mode command
// (semi-transparency rate) and the four vertex colours.
typedef struct {
    u16 tpage;    /* 0x00 */
    u8 pad2[0x2]; /* 0x02 */
    u32 rgb[4];   /* 0x04 */
} LightConeStyle;

// Last element of the primitive buffer TextBoxDraw allocates after its
// POLY_FT4 frame pieces: the black quad inside the frame and a draw mode
// command (0xE1000640) linked after it, so the GPU runs it first.
typedef struct {
    POLY_F4 poly;  /* 0x00 */
    DR_TPAGE mode; /* 0x18 */
} TextBoxShade;

// TextBoxDraw's flags.
#define TEXT_BOX_FIGURE 0x1 // SHEET_TEXT_BOX_FIGURE over the box
#define TEXT_BOX_FRONT 0x2  // at OT entry 1, in front of entry 2

extern Entity* g_RigHeldActor;
extern Weapon g_Weapons[WEAPON_COUNT];
extern u8 g_CheckpointPath[1];
extern s16 g_CheckpointPoint[1];
extern s16 g_CheckpointStep[1];

void EntityPointersClear(void);
s32 PathSignedDistance(PathState* state, s32* pos);
void RigBeamStateInit(ScriptCtx* ctx);
void RigBeamStateUpdate(ScriptCtx* ctx);
void RigBeamAddCollisionBoxes(ScriptCtx* ctx);
void RigCarrySpring(ScriptCtx* ctx);
void RigSwingCableUpdate(ScriptCtx* ctx, Entity* grabber, Entity* heldEnt);
void RigBeamOnHitGrab(ScriptCtx* ctx);
void RigBeamReleaseHeld(ScriptCtx* ctx);
void NativeTiltOnContact(ScriptCtx* ctx);
void NativeTiltSettle(ScriptCtx* ctx);
void NativeSaveCheckpoint(ScriptCtx* ctx);
void NativeSolidFlat(ScriptCtx* ctx);
void NativeContactSolidFlat(ScriptCtx* ctx);
void NativeSolidFlatLaunch(ScriptCtx* ctx);
void func_8002CC6C(ScriptCtx* ctx);
void NativeSolidDome(ScriptCtx* ctx);
void func_8002CCD4(ScriptCtx* ctx);
void NativeCameraQuake(ScriptCtx* ctx);
void NativeImpactEffect(ScriptCtx* ctx);
void WeaponSelect(EntityData* data, s8 index);
void NativeWeaponSelect(ScriptCtx* ctx);
void WeaponFire(ScriptCtx* ctx);
void NativeRollDownSlope(ScriptCtx* ctx);
void NativeAimAtTarget(ScriptCtx* ctx);
void NativeCopyTransform(ScriptCtx* ctx);
void NativePlaceAtPoint(ScriptCtx* ctx);
void NativePlaceAtBox(ScriptCtx* ctx);
void NativeRunPointHandler(ScriptCtx* ctx);
void NativeParticleRing(ScriptCtx* ctx);
void NativeScreenFlashBlue(ScriptCtx* ctx);
void NativeCameraShake(ScriptCtx* ctx);
void NativeSparks(ScriptCtx* ctx);
void NativeRing(ScriptCtx* ctx);
void ParticleUpdateGrow(Particle* node);
void NativeRingShot(ScriptCtx* ctx);
void NativePullContactToCenter(ScriptCtx* ctx);
void NativeParticlesAtContact(ScriptCtx* ctx);
void NativeLiftContact(ScriptCtx* ctx);
void NativeBubble(ScriptCtx* ctx);
void NativeGlowShot(ScriptCtx* ctx);
void ParticleUpdateFadeOut(Particle* node);
void ParticleUpdateFlameToSmoke(Particle* node);
void NativeFlameJet(ScriptCtx* ctx);
void LightConeBuild(
    ScriptCtx* ctx, Entity* ent, EntityData* data, LightConePoint* points);
void LightConeAddBoxes(Entity* ent, EntityData* data, LightConePoint* points);
void LightConeDraw(LightConePoint* points);
void LightConeDrawHook(Entity* ent);
void NativeLightCone(ScriptCtx* ctx);
void LightConeQuadDraw(
    LightConePoint* p0, LightConePoint* p1, LightConePoint* p2,
    LightConePoint* p3, LightConeQuad* prim, LightConeStyle* style);
void NativeSpinAsWheel(ScriptCtx* ctx);
void NativeMeasureSlope(ScriptCtx* ctx);
void NativeTextPrint(ScriptCtx* ctx);
void NativeTextQueue(ScriptCtx* ctx);
void NativeTextWidth(ScriptCtx* ctx);
void NativeTextPrintNumber(ScriptCtx* ctx);
void NativeOscillate(ScriptCtx* ctx);
void NativeOrbitTarget(ScriptCtx* ctx);
void ParticleUpdateDriftThenBurst(Particle* node);
void ParticleUpdateCycleColor(Particle* node);
void ParticleUpdatePuffOnEnd(Particle* node);
void ParticleUpdateFlicker(Particle* node);
void ParticleUpdateBounce(Particle* node);
void ParticleUpdateBounceBurst(Particle* node);
void ParticleUpdateBurstOnEnd(Particle* node);
void ParticleUpdateEmitOnEnd(Particle* node);
void ParticleSetParam(s32 field, s32 value);
s32 ParticleGetParam(s32 field);
void ParticleEmit(ParticleEmitter* desc, Entity* ent, s32* origin, s32 angle);
void NativeParticle(ScriptCtx* ctx);
void NativeCdMusicPlay(ScriptCtx* ctx);
void NativeParticlesThrownUp(ScriptCtx* ctx);
void NativeNop(ScriptCtx* ctx);
void NativeWarpToDestination(ScriptCtx* ctx);
void NativeDarkGlow(ScriptCtx* ctx);
void TextBoxPieceDraw(POLY_FT4* prim, SpriteFrame* frame, s32 otz);
void TextBoxDraw(s32 x, s32 y, s32 w, s32 h, s32 flags);
void NativeTextBoxDraw(ScriptCtx* ctx);
void NativeSpawnPointDistance(ScriptCtx* ctx);
void NativeResultsScreen(ScriptCtx* ctx);
void NativeContinueScreen(ScriptCtx* ctx);
void NativeTargetSpawnPoint(ScriptCtx* ctx);
void ScriptNativeDispatch(ScriptCtx* ctx, s32 index);

#endif
