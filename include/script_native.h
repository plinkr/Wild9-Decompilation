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

#define WEAPON_COUNT 6

// A weapon Wex fires (g_Weapons, by his EntityData.unk160[0]): the class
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
#define TEXT_BOX_FOOTER 0x1 // the piece of sprite slot 0x54 below the box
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
void NativeFlatGlow(ScriptCtx* ctx);
void TextBoxPieceDraw(POLY_FT4* prim, SpriteFrame* frame, s32 otz);
void TextBoxDraw(s32 x, s32 y, s32 w, s32 h, s32 flags);
void NativeTextBoxDraw(ScriptCtx* ctx);
void NativeSpawnPointDistance(ScriptCtx* ctx);
void NativeResultsScreen(ScriptCtx* ctx);
void NativeContinueScreen(ScriptCtx* ctx);
void NativeTargetSpawnPoint(ScriptCtx* ctx);
void ScriptNativeDispatch(ScriptCtx* ctx, s32 index);

#endif
