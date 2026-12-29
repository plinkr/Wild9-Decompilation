// SPDX-License-Identifier: AGPL-3.0-or-later

// The script module (src/game/script.c): the opcode handlers of the entity
// scripts (s_ScriptOpcodes by opcode) and ScriptThreadRun, which runs a thread
// until a handler returns 0. The handlers read their operands from the
// stream at g_ScriptPc with the readers ScriptReadU8 to ScriptReadS32 (the
// natives call three of them) and skip an instruction with
// ScriptSkipInstruction. The prototypes are in ROM order: GCC emits the
// readers' copies in the order of their first declaration.
//
// A handler is ScriptOp and what it does, verb first (ScriptOpSetTarget,
// ScriptOpPlaySound), without its opcode, which s_ScriptOpcodes gives. A
// test that skips the next instruction when it fails is ScriptOpIf and the
// test (ScriptOpIfTargetDistance). The operations on one store name the store
// first: Reg a register of the thread (ScriptCtx.regs), EntityVar an entity
// variable (s_EntityVars), Global a word of g_ScriptGlobals.words; Imm or Reg
// at the end tells an immediate operand from a register one (ScriptOpRegAddImm,
// ScriptOpRegAddReg). A handler whose effect is not known keeps its address.

#ifndef WILD9_SCRIPT_H
#define WILD9_SCRIPT_H

#include "types.h"
#include "decomp.h"

// The comparisons of ScriptCompare, which the conditional handlers that
// compare a value share (`value op operand`); 0 and 1 are each handler's
// own tests.
enum {
    SCRIPT_CMP_EQ = 2,
    SCRIPT_CMP_NE,
    SCRIPT_CMP_LT,
    SCRIPT_CMP_LE,
    SCRIPT_CMP_GT,
    SCRIPT_CMP_GE
};

// Those tests 0 and 1: of ScriptOpIfHeightAboveGround (a solid counts as
// ground), ScriptOpIfTarget (a live target) and ScriptOpIfOnPath.
enum {
    SCRIPT_TEST_IN_AIR = 0,
    SCRIPT_TEST_ON_GROUND = 1,
    SCRIPT_TEST_NO_TARGET = 0,
    SCRIPT_TEST_HAS_TARGET = 1,
    SCRIPT_TEST_ON_PATH = 0,
    SCRIPT_TEST_OFF_PATH = 1
};

// The named tests past the comparisons: one numbering that the conditional
// handlers share, each taking the codes of its own tests. The target's side
// (EntityTarget.side) and the facing are -1 for left and 1 for right along the
// path; AHEAD and BEHIND are along the facing, ABOVE and BELOW compare the
// target's height difference with the operand (y grows down).
enum {
    SCRIPT_TEST_ANIM_ENDED = 8,
    SCRIPT_TEST_ANIM_RUNNING,
    SCRIPT_TEST_TARGET_LEFT,
    SCRIPT_TEST_TARGET_RIGHT,
    SCRIPT_TEST_TARGET_ABOVE,
    SCRIPT_TEST_TARGET_BELOW,
    SCRIPT_TEST_TARGET_LIST,
    SCRIPT_TEST_TARGET_CLASS,
    SCRIPT_TEST_TARGET_SAME_PATH,
    SCRIPT_TEST_TARGET_OTHER_PATH,
    SCRIPT_TEST_FACING_LEFT,
    SCRIPT_TEST_FACING_RIGHT,
    SCRIPT_TEST_FACING_TARGET,
    SCRIPT_TEST_FACING_AWAY,
    SCRIPT_TEST_TARGET_NOT_LIST,
    SCRIPT_TEST_TARGET_NOT_CLASS,
    SCRIPT_TEST_AHEAD,
    SCRIPT_TEST_BEHIND,
    SCRIPT_TEST_TARGET_VARIANT = 0x1B,
    SCRIPT_TEST_TARGET_NOT_VARIANT,
    SCRIPT_TEST_TURN_DONE,
    SCRIPT_TEST_TARGET_FACING_US
};

// The mask tests of ScriptOpIfEntityVarMask, ScriptOpIfGlobalMask and
// ScriptOpIfRegMask on `value & mask`: no bit of the mask set, any set, all
// set, not all set. ScriptOpIfRegMask compares with the register, not the
// mask, for the last two: no bit of the register outside the mask, or some.
enum {
    SCRIPT_MASK_NONE,
    SCRIPT_MASK_ANY,
    SCRIPT_MASK_ALL,
    SCRIPT_MASK_NOT_ALL
};

// The modes of the handlers that take one, in ROM order.

// ScriptOpSetPartVisible.
enum { SCRIPT_PART_HIDE, SCRIPT_PART_SHOW };

// ScriptOpSetFacing: -1, 0 and 1 are the facing itself; ANGLE takes the angle
// in a register.
enum {
    SCRIPT_FACE_TARGET = 2,
    SCRIPT_FACE_AWAY,
    SCRIPT_FACE_REVERSE,
    SCRIPT_FACE_ANGLE
};

// ScriptOpPlaceOnLedge and ScriptOpPlaceOnSolidEdge: whether the register
// counts tenths of the entity's height down from the edge or up from the hang.
enum { SCRIPT_EDGE_FROM_TOP, SCRIPT_EDGE_FROM_HANG };

// ScriptOpSetEntity: the entity the thread goes on with. ScriptOpSetTarget
// numbers the same ones in another order, and neither follows SELECT_*
// (world.h). SAVE keeps the current one for RESTORE; REG is a pointer in a
// register.
enum {
    SCRIPT_ENTITY_SAVE,
    SCRIPT_ENTITY_RESTORE,
    SCRIPT_ENTITY_TARGET,
    SCRIPT_ENTITY_SPAWNED,
    SCRIPT_ENTITY_HELD,
    SCRIPT_ENTITY_PARENT,
    SCRIPT_ENTITY_CONTACT,
    SCRIPT_ENTITY_PLAYER,
    SCRIPT_ENTITY_REG
};

// ScriptOpSetTarget: the entity's new target.
enum {
    SCRIPT_TARGET_SAVE,
    SCRIPT_TARGET_RESTORE,
    SCRIPT_TARGET_CONTACT,
    SCRIPT_TARGET_SPAWNED,
    SCRIPT_TARGET_PARENT,
    SCRIPT_TARGET_HELD,
    SCRIPT_TARGET_PLAYER,
    SCRIPT_TARGET_REG
};

// ScriptOpRemove: the mode that neither removes the entity nor ends the run of
// the thread. The others are only indices of s_ScriptRemoveFlags.
#define SCRIPT_REMOVE_NO_RESPAWN_ONLY 2

// ScriptOpRestartThread: the threads of EntityData.
enum { SCRIPT_THREAD_0, SCRIPT_THREAD_1, SCRIPT_THREAD_MAIN };

// ScriptOpState: SET stores props.state, the others test it, the entity's or
// its target's.
enum {
    SCRIPT_STATE_SET,
    SCRIPT_STATE_IS,
    SCRIPT_STATE_IS_NOT,
    SCRIPT_STATE_TARGET_IS,
    SCRIPT_STATE_TARGET_IS_NOT
};

// EntityVarBitOp, of ScriptOpEntityVarBitOpImm and ScriptOpEntityVarBitOpReg.
enum { SCRIPT_BIT_OR, SCRIPT_BIT_AND };

// ScriptOpSetSpriteMode: what the entity is drawn as.
enum { SCRIPT_DRAW_MODEL, SCRIPT_DRAW_SPRITE };

// ScriptOpSetAnimTime. END is past the clip's end.
enum { SCRIPT_ANIM_TIME_SET, SCRIPT_ANIM_TIME_END, SCRIPT_ANIM_TIME_ADD };

// ScriptOpGlobalVar, on a word of g_ScriptGlobals.words: with AT_REG, a
// register has its index.
enum {
    SCRIPT_GLOBAL_LOAD,
    SCRIPT_GLOBAL_STORE_IMM,
    SCRIPT_GLOBAL_STORE_REG,
    SCRIPT_GLOBAL_LOAD_AT_REG,
    SCRIPT_GLOBAL_STORE_IMM_AT_REG,
    SCRIPT_GLOBAL_STORE_REG_AT_REG
};

// ScriptOpAimAtEntity. PATH_PITCH is the pitch alone, along the path.
enum { SCRIPT_AIM_YAW_PITCH, SCRIPT_AIM_PATH_PITCH };

// ScriptOpStartOrEndThread: START adds a thread, END ends the calling one.
enum { SCRIPT_START_THREAD, SCRIPT_END_THREAD };

// ScriptOpEditSpawnPoint: the member of the entity's spawn point, or its
// SPAWN_* flag, to set (OFF_PATH clears SPAWN_ON_PATH). PLACE moves the point
// to the entity; CREATE gives the entity one first.
enum {
    SCRIPT_SPAWN_PLACE,
    SCRIPT_SPAWN_VARIANT,
    SCRIPT_SPAWN_CLASS,
    SCRIPT_SPAWN_VIEW_MARGIN_X,
    SCRIPT_SPAWN_VIEW_TOP,
    SCRIPT_SPAWN_VIEW_BOTTOM,
    SCRIPT_SPAWN_VIEW_DEPTH,
    SCRIPT_SPAWN_ROT_X,
    SCRIPT_SPAWN_ROT_Y,
    SCRIPT_SPAWN_INITIALIZED,
    SCRIPT_SPAWN_CREATE,
    SCRIPT_SPAWN_OFF_PATH,
    SCRIPT_SPAWN_ON_PATH,
    SCRIPT_SPAWN_NO_RESTORE,
    SCRIPT_SPAWN_ALWAYS
};

// ScriptOpSetTargetSpeedFromPad: the axis of pad 0.
enum {
    SCRIPT_STICK_RIGHT_X,
    SCRIPT_STICK_RIGHT_Y,
    SCRIPT_STICK_LEFT_X,
    SCRIPT_STICK_LEFT_Y
};

// ScriptOpMemoryCard. RECHECK has the next POLL read the card again.
enum {
    SCRIPT_CARD_POLL,
    SCRIPT_CARD_LOAD,
    SCRIPT_CARD_SAVE,
    SCRIPT_CARD_FORMAT,
    SCRIPT_CARD_RECHECK
};

// ScriptOpBossHealthBar.
enum { SCRIPT_BOSS_BAR_SET_UP, SCRIPT_BOSS_BAR_DRAW };

// High bits of the operand bytes, over a register, selector or mode number.
// Each handler gives the bit one of these meanings.
#define SCRIPT_REG 0x80          // the value is the number of a register
#define SCRIPT_NOT 0x80          // the test is negated
#define SCRIPT_CALL 0x80         // the jump keeps a return address
#define SCRIPT_STORE 0x80        // from the register, not into it
#define SCRIPT_CONTACT 0x80      // of the contact, not of the entity
#define SCRIPT_ANIM_CURRENT 0x80 // the current frame, not the frame count
#define SCRIPT_DAMAGE_VALUE 0x80 // the damage itself, not an attacker
#define SCRIPT_SHAKE_ANY 0x80    // a negative shake counts too
#define SCRIPT_CLIP_REG 0x4000   // SCRIPT_REG of ScriptOpSetAnim's halfwords
#define SCRIPT_INDEX_REG 0x8000  // SCRIPT_REG of ScriptOpIfGlobalMask's index

// ScriptOpPlaySound, over the voice's register. ScriptOpUpdateSound reads only
// ID_REG and CENTERED.
#define SCRIPT_SOUND_ID_REG 0x10     // the id is the number of a register
#define SCRIPT_SOUND_POSITIONAL 0x20 // without SFX_NOT_POSITIONAL
#define SCRIPT_SOUND_NO_VOICE 0x40 // keeps no voice, plays nothing at volume 0
#define SCRIPT_SOUND_CENTERED 0x80 // full volume and centred

// ScriptOpPlaySound and ScriptOpUpdateSound, for the number of a register that
// scales the volume or the frequency: not scaled.
#define SCRIPT_NO_REG 0x80

// ScriptOpIfPad, over the number of the pad.
#define SCRIPT_PAD_NONE 0x2        // holds with none of the buttons
#define SCRIPT_PAD_DEFAULT_MAP 0x4 // reads defaultButtons

// ScriptOpSetTexAnim, over the field.
#define SCRIPT_TEX_ANIM_REG 0x40
#define SCRIPT_TEX_ANIM_LEVEL 0x80

// Opcode of the script interpreter (s_ScriptOpcodes, 0xBC entries): the handler
// ScriptThreadRun calls with the stream past the opcode byte (it returns 0 to
// stop), and the size ScriptSkipInstruction adds to skip the whole instruction.
typedef struct {
    s32 (*handler)(ScriptCtx*); /* 0x00 */
    s8 size;                    /* 0x04 */
    u8 pad5[0x3];               /* 0x05 */
} ScriptOpcode;

// Entity variable of the scripts (s_EntityVars, 0x81 entries): byte offset
// into EntityData and access width (1, 2 or 4), as EntityVarSet, EntityVarGet,
// EntityVarAdd and EntityVarBitOp read and write it.
typedef struct {
    u16 offset; /* 0x00 */
    u8 size;    /* 0x02 */
    u8 pad3;    /* 0x03 */
} EntityVar;

// 0x40-byte memory card save at s_CardSave; its first and last words are the
// markers "aaaa" and "zzzz". ScriptOpMemoryCard reads it with CardReadFile and
// writes it with CardWriteFile; `words` mirrors g_ScriptGlobals.words[0..11].
typedef struct {
    s32 startMarker; /* 0x00 */
    s32 unk4;        /* 0x04 */
    s32 unk8;        /* 0x08 */
    s32 words[12];   /* 0x0C */
    s32 endMarker;   /* 0x3C */
} CardSave;

extern Entity* g_CameraFocusEntity;
extern s32 g_CameraFocusDepthTarget;
extern s32 g_CameraFocusDepth;
extern s8 g_ScreenFeedbackPulseActive;
extern Entity* g_SpawnedActor;
extern s32 g_CameraPathMode;

s32 ScriptOpTargetNearest(ScriptCtx* ctx);
s32 ScriptOpTargetFirst(ScriptCtx* ctx);
s32 ScriptOpTargetNearest3d(ScriptCtx* ctx);
s32 ScriptOpTargetRandom(ScriptCtx* ctx);
s32 ScriptOpTargetNearestEnemy(ScriptCtx* ctx);
s32 ScriptOpUpdateTarget(ScriptCtx* ctx);
s32 ScriptOpIfTargetDistance(ScriptCtx* ctx);
s32 ScriptOpNop(ScriptCtx* ctx);
s32 ScriptOpIfHeightAboveGround(ScriptCtx* ctx);
s32 ScriptOpSetAnimSpeedImm(ScriptCtx* ctx);
s32 ScriptOpSetAnimSpeedReg(ScriptCtx* ctx);
s32 ScriptOpIfDropDistance(ScriptCtx* ctx);
s32 ScriptOpIfPathEndDistance(ScriptCtx* ctx);
s32 ScriptOpSyncAnim(ScriptCtx* ctx);
s32 ScriptOpSetAnim(ScriptCtx* ctx);
s32 ScriptOpGetAnimFrame(ScriptCtx* ctx);
s32 ScriptOpGetSlope(ScriptCtx* ctx);
s32 EntityIsOnPath(Entity* ent, s32 path, s32 point);
s32 ScriptOpIfOnPath(ScriptCtx* ctx);
s32 ScriptOpIfTargetSamePath(ScriptCtx* ctx);
s32 ScriptOpSetMoveSpeed(ScriptCtx* ctx);
s32 ScriptOpSetSlopeSpeeds(ScriptCtx* ctx);
s32 ScriptOpSetAccel(ScriptCtx* ctx);
s32 ScriptOpSetDecel(ScriptCtx* ctx);
void EntityPropsSetTargetSpeedX(EntityProps* props, s32 factor);
s32 ScriptOpSetTargetSpeedXImm(ScriptCtx* ctx);
s32 ScriptOpSetTargetSpeedXReg(ScriptCtx* ctx);
s32 ScriptOpSetSpeedXReg(ScriptCtx* ctx);
s32 ScriptOpSetSpeedXImm(ScriptCtx* ctx);
s32 ScriptOpSetTargetSpeedZImm(ScriptCtx* ctx);
s32 ScriptOpSetTargetSpeedZReg(ScriptCtx* ctx);
s32 ScriptOpMove(ScriptCtx* ctx);
void EntityRotSet(Entity* ent, u8 which, s16 value);
s32 ScriptOpSetRotImm(ScriptCtx* ctx);
s32 ScriptOpSetRotReg(ScriptCtx* ctx);
void EntityRotAdd(Entity* ent, u8 which, s16 value);
s32 ScriptOpAddRotImm(ScriptCtx* ctx);
s32 ScriptOpAddRotReg(ScriptCtx* ctx);
void EntityRotSpin(Entity* ent, u8 which, s16 value);
s32 ScriptOpSpinRotImm(ScriptCtx* ctx);
s32 ScriptOpSpinRotReg(ScriptCtx* ctx);
void EntityRotTurn(Entity* ent, u8 which, s16 value);
s32 ScriptOpTurnRotImm(ScriptCtx* ctx);
s32 ScriptOpTurnRotReg(ScriptCtx* ctx);
s32 ScriptOpLoopBegin(ScriptCtx* ctx);
s32 ScriptOpLoopEnd(ScriptCtx* ctx);
s32 ScriptOpGoto(ScriptCtx* ctx);
s32 ScriptOpGosub(ScriptCtx* ctx);
s32 ScriptOpReturn(ScriptCtx* ctx);
s32 ScriptOpSaveReturn(ScriptCtx* ctx);
s32 ScriptOpRestoreReturn(ScriptCtx* ctx);
s32 ScriptOpSetGravityScale(ScriptCtx* ctx);
s32 func_800342C8(ScriptCtx* ctx);
s32 ScriptOpSetJumpSpeed(ScriptCtx* ctx);
s32 ScriptOpJump(ScriptCtx* ctx);
s32 ScriptOpSetBounce(ScriptCtx* ctx);
s32 ScriptOpSetHitPoints(ScriptCtx* ctx);
s32 ScriptOpSetAttack(ScriptCtx* ctx);
s32 ScriptOpSetSquashStretch(ScriptCtx* ctx);
s32 ScriptOpSetAxisScale(ScriptCtx* ctx);
s32 ScriptOpSetPartScale(ScriptCtx* ctx);
s32 ScriptOpSetPartVisible(ScriptCtx* ctx);
s32 func_8003482C(ScriptCtx* ctx);
s32 SfxVolumeFromEntity(ScriptCtx* ctx);
s32 SfxPanFromEntity(ScriptCtx* ctx);
s32 ScriptOpPlaySound(ScriptCtx* ctx);
s32 ScriptOpUpdateSound(ScriptCtx* ctx);
s32 ScriptOpSetFacing(ScriptCtx* ctx);
s32 ScriptOpSetTurnRate(ScriptCtx* ctx);
s32 ScriptOpIfAnimFrame(ScriptCtx* ctx);
s32 ScriptOpIfFacing(ScriptCtx* ctx);
s32 ScriptOpSetAnimFlags(ScriptCtx* ctx);
s32 ScriptOpSpawnChild(ScriptCtx* ctx);
s32 ScriptOpRemove(ScriptCtx* ctx);
s32 ScriptOpIfFacingLedge(ScriptCtx* ctx);
s32 ScriptOpPlaceOnLedge(ScriptCtx* ctx);
s32 ScriptOpIfPad(ScriptCtx* ctx);
s32 ScriptOpIfTarget(ScriptCtx* ctx);
s32 ScriptOpWait(ScriptCtx* ctx);
s32 ScriptOpWaitRandom(ScriptCtx* ctx);
s32 ScriptOpWaitUntil(ScriptCtx* ctx);
s32 ScriptOpSetMoveSpeedY(ScriptCtx* ctx);
s32 ScriptOpSetTargetSpeedYImm(ScriptCtx* ctx);
s32 ScriptOpSetSpeedYImm(ScriptCtx* ctx);
s32 ScriptOpSetTargetSpeedYReg(ScriptCtx* ctx);
s32 ScriptOpSetSpeedYReg(ScriptCtx* ctx);
s32 ScriptOpSetAccelY(ScriptCtx* ctx);
s32 ScriptOpSetDecelY(ScriptCtx* ctx);
s32 ScriptOpIfPathFlag(ScriptCtx* ctx);
s32 ScriptOpIfTargetPathFlag(ScriptCtx* ctx);
s32 ScriptOpCallNative(ScriptCtx* ctx);
s32 ScriptOpCallRide(ScriptCtx* ctx);
s32 ScriptOpRandomBranch(ScriptCtx* ctx);
s32 ScriptOpSwitch(ScriptCtx* ctx);
s32 ScriptOpIfSprite(ScriptCtx* ctx);
s32 ScriptOpIfEntityExists(ScriptCtx* ctx);
s32 ScriptOpSetEntity(ScriptCtx* ctx);
s32 ScriptOpSetTarget(ScriptCtx* ctx);
s32 ScriptOpIfFallDistance(ScriptCtx* ctx);
s32 ScriptOpSetPropsFlags(ScriptCtx* ctx);
s32 ScriptOpIfSurface(ScriptCtx* ctx);
s32 ScriptOpRestartThread(ScriptCtx* ctx);
s32 ScriptOpState(ScriptCtx* ctx);
s32 ScriptOpSetVisible(ScriptCtx* ctx);
void EntityVarSet(u8* data, u8 field, s32 value);
s32 EntityVarGet(u8* data, u8 field);
void EntityVarAdd(u8* data, u8 field, s32 value);
void EntityVarBitOp(u8* data, u8 field, u8 op, s32 value);
s32 ScriptOpEntityVarGet(ScriptCtx* ctx);
s32 ScriptOpEntityVarSetImm(ScriptCtx* ctx);
s32 ScriptOpEntityVarSetReg(ScriptCtx* ctx);
s32 ScriptOpEntityVarAddImm(ScriptCtx* ctx);
s32 ScriptOpEntityVarAddReg(ScriptCtx* ctx);
s32 ScriptOpEntityVarBitOpImm(ScriptCtx* ctx);
s32 ScriptOpEntityVarBitOpReg(ScriptCtx* ctx);
s32 ScriptOpIfEntityVar(ScriptCtx* ctx);
s32 ScriptOpIfEntityVarMask(ScriptCtx* ctx);
s32 ScriptOpIfRegMask(ScriptCtx* ctx);
s32 ScriptOpSetSpriteMode(ScriptCtx* ctx);
s32 ScriptOpSetSpriteParam(ScriptCtx* ctx);
s32 ScriptOpAddCollisionBoxImm(ScriptCtx* ctx);
s32 ScriptOpSetList(ScriptCtx* ctx);
s32 ScriptOpSetAnimTime(ScriptCtx* ctx);
s32 ScriptOpGlobalVar(ScriptCtx* ctx);
s32 ScriptCompare(s32 value, u8 op, s32 operand);
s32 ScriptOpIfGlobal(ScriptCtx* ctx);
s32 ScriptOpIfGlobalMask(ScriptCtx* ctx);
s32 ScriptOpIfPoint(ScriptCtx* ctx);
s32 ScriptOpAimAtEntity(ScriptCtx* ctx);
s32 ScriptOpRegSetReg(ScriptCtx* ctx);
s32 ScriptOpRegSetImm(ScriptCtx* ctx);
s32 ScriptOpRegAddReg(ScriptCtx* ctx);
s32 ScriptOpRegAddImm(ScriptCtx* ctx);
s32 ScriptOpRegSubReg(ScriptCtx* ctx);
s32 ScriptOpRegSubImm(ScriptCtx* ctx);
s32 ScriptOpRegAndReg(ScriptCtx* ctx);
s32 ScriptOpRegAndImm(ScriptCtx* ctx);
s32 ScriptOpRegOrReg(ScriptCtx* ctx);
s32 ScriptOpRegOrImm(ScriptCtx* ctx);
s32 ScriptOpRegXorReg(ScriptCtx* ctx);
s32 ScriptOpRegXorImm(ScriptCtx* ctx);
s32 ScriptOpRegNeg(ScriptCtx* ctx);
s32 ScriptOpRegNot(ScriptCtx* ctx);
s32 ScriptOpRegRandomReg(ScriptCtx* ctx);
s32 ScriptOpRegRandomImm(ScriptCtx* ctx);
s32 ScriptOpRegMulReg(ScriptCtx* ctx);
s32 ScriptOpRegMulImm(ScriptCtx* ctx);
s32 ScriptOpRegDivReg(ScriptCtx* ctx);
s32 ScriptOpRegDivImm(ScriptCtx* ctx);
s32 ScriptOpRegModReg(ScriptCtx* ctx);
s32 ScriptOpRegModImm(ScriptCtx* ctx);
s32 ScriptOpRegShlReg(ScriptCtx* ctx);
s32 ScriptOpRegShlImm(ScriptCtx* ctx);
s32 ScriptOpRegShrReg(ScriptCtx* ctx);
s32 ScriptOpRegShrImm(ScriptCtx* ctx);
s32 ScriptOpRegSin(ScriptCtx* ctx);
s32 ScriptOpRegAtan2(ScriptCtx* ctx);
s32 ScriptOpIfRegReg(ScriptCtx* ctx);
s32 ScriptOpIfRegImm(ScriptCtx* ctx);
s32 ScriptOpRegLoadScriptByte(ScriptCtx* ctx);
s32 ScriptOpStartOrEndThread(ScriptCtx* ctx);
s32 ScriptOpEditSpawnPoint(ScriptCtx* ctx);
s32 ScriptOpSetPositionImm(ScriptCtx* ctx);
s32 ScriptOpSetPositionReg(ScriptCtx* ctx);
s32 ScriptOpSetTargetSpeedFromPad(ScriptCtx* ctx);
s32 ScriptOpScatterParts(ScriptCtx* ctx);
s32 ScriptOpSetCameraFocus(ScriptCtx* ctx);
Entity* CameraFocusGet(void);
s32 ScriptOpDamage(ScriptCtx* ctx);
s32 ScriptOpRespawnAtCheckpoint(ScriptCtx* ctx);
s32 ScriptOpStartScreenFeedbackPulse(ScriptCtx* ctx);
void ScreenFeedbackPulseStart(s32 count);
void ScreenFeedbackPulseTick(void);
s32 ScriptOpSpawnParticlesInBox(ScriptCtx* ctx);
s32 ScriptOpSpawnParticlesOutward(ScriptCtx* ctx);
s32 ScriptOpSpawnParticlesOnShell(ScriptCtx* ctx);
s32 ScriptOpSkipByte(ScriptCtx* ctx);
s32 ScriptOpSkipString(ScriptCtx* ctx);
s32 ScriptOpAddRigEnergy(ScriptCtx* ctx);
s32 ScriptOpSpawnPointId(ScriptCtx* ctx);
s32 ScriptOpRigHeldImpact(ScriptCtx* ctx);
s32 ScriptOpIfSpawnPointInitialized(ScriptCtx* ctx);
s32 ScriptOpGetShakeProximity(ScriptCtx* ctx);
s32 ScriptOpSetSpriteScreen(ScriptCtx* ctx);
s32 ScriptOpIfHeldByRig(ScriptCtx* ctx);
s32 ScriptOpClearLifeGlobals(ScriptCtx* ctx);
s32 ScriptOpGetHudPosition(ScriptCtx* ctx);
s32 ScriptOpSetTexAnim(ScriptCtx* ctx);
s32 ScriptOpGetContactBox(ScriptCtx* ctx);
s32 ScriptOpGetDistance3d(ScriptCtx* ctx);
s32 ScriptOpIfFacingSolidEdge(ScriptCtx* ctx);
s32 ScriptOpPlaceOnSolidEdge(ScriptCtx* ctx);
s32 ScriptOpSkipNext(ScriptCtx* ctx);
s32 ScriptOpGetPartPosition(ScriptCtx* ctx);
s32 ScriptOpGetFrameCount(ScriptCtx* ctx);
s32 ScriptOpPlaceAtSpawnPoint(ScriptCtx* ctx);
s32 ScriptOpGetSpawnPointDistance(ScriptCtx* ctx);
s32 ScriptOpMemoryCard(ScriptCtx* ctx);
s32 ScriptOpClearSurface(ScriptCtx* ctx);
s32 ScriptOpSetMusicVolume(ScriptCtx* ctx);
void BossHealthBarDraw(Entity* ent);
s32 ScriptOpBossHealthBar(ScriptCtx* ctx);
s32 ScriptOpAddCollisionBoxReg(ScriptCtx* ctx);
s32 ScriptOpRumblePad(ScriptCtx* ctx);
s32 ScriptOpGetTextCharFrame(ScriptCtx* ctx);
void ScriptThreadRun(ScriptCtx* ctx);
s32 ScriptReadU8(void);
s32 ScriptReadU16(void);
u32 ScriptReadU32(void);
s32 ScriptReadS8(void);
s32 ScriptReadS16(void);
s32 ScriptReadS32(void);
void ScriptSkipInstruction(void);

#endif
