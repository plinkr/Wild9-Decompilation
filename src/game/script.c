// SPDX-License-Identifier: AGPL-3.0-or-later
// The script module (ScriptOpTargetNearest to ScriptSkipInstruction): see
// script.h.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "gte.h"
#include "main.h"
#include "anim.h"
#include "path.h"
#include "world.h"
#include "music.h"
#include "frame.h"
#include "rng.h"
#include "cdd.h"
#include "camera.h"
#include "collision_box.h"
#include "text.h"
#include "sprite.h"
#include "particle.h"
#include "solid.h"
#include "actor.h"
#include "entity_event.h"
#include "script_native.h"
#include "script.h"
#include "ride.h"
#include "entity_script.h"
#include "trigger.h"
#include "sound.h"
#include "hud.h"
#include "results.h"
#include "script_globals.h"
#include "card.h"

Entity* g_CameraFocusEntity = NULL;
s32 g_CameraFocusDepthTarget = 0;
s32 g_CameraFocusDepth = 0;
s8 g_ScreenFeedbackPulseActive = 0;

// Values of s_CardState past the results of card.h, for a card with no readable
// save: no free block, or room for one.
#define CARD_STATE_FULL 8
#define CARD_STATE_ROOM 9

static s32 s_CardState = 0;
static char* s_CardSaveName = "bu00:BASLUS-00425";
static s32 s_CardChannel = 0;
static char* s_CardDevice = "bu00:";

static Entity* s_ScriptSavedEntity;
Entity* g_SpawnedActor;
s32 g_BossBarIcon;
s32 g_BossBarMaxHitPoints;
u8* g_ScriptPc;
s32 g_CameraPathMode;
s32 g_ScreenFeedbackPulseTimer;
u16 g_ScreenFeedbackPulsePhaseX;
u16 g_ScreenFeedbackPulsePhaseY;
u16 g_ScreenFeedbackPulsePhaseScale;

//! @bug ScriptSkipInstruction trusts these lengths, and eleven differ from
//! what the handlers read. Two bytes short: 0x44 (6 bytes); one byte short:
//! 0x77 (4), 0x84 (9), 0xA9 (1), 0xAD (2) and 0xBA (5); two bytes long: 0x7C
//! (15). Of variable length: 0x3E (7 for native 34, 5 for native 41 modes 5
//! to 7), 0x3F (2 and 3 per entry; 3 only with none), 0x82 (a string) and
//! 0xA5 (3 and 2 per case). A skip then lands inside an instruction; 0xA5 and
//! 0xA9, given 0, are not skipped but run.
static ScriptOpcode s_ScriptOpcodes[] = {
    {ScriptOpTargetNearest, 6},            // 0x00
    {ScriptOpNop, 1},                      // 0x01
    {ScriptOpIfHeightAboveGround, 4},      // 0x02
    {ScriptOpSetAnimSpeedImm, 3},          // 0x03
    {ScriptOpIfDropDistance, 5},           // 0x04
    {ScriptOpSetAnim, 7},                  // 0x05
    {ScriptOpGetSlope, 2},                 // 0x06
    {ScriptOpIfOnPath, 5},                 // 0x07
    {ScriptOpIfTargetSamePath, 5},         // 0x08
    {ScriptOpSetMoveSpeed, 3},             // 0x09
    {ScriptOpSetSlopeSpeeds, 5},           // 0x0A
    {ScriptOpSetAccel, 3},                 // 0x0B
    {ScriptOpSetDecel, 3},                 // 0x0C
    {ScriptOpSetTargetSpeedXImm, 3},       // 0x0D
    {ScriptOpSetRotImm, 4},                // 0x0E
    {ScriptOpSetRotReg, 3},                // 0x0F
    {ScriptOpAddRotImm, 4},                // 0x10
    {ScriptOpAddRotReg, 3},                // 0x11
    {ScriptOpSpinRotImm, 4},               // 0x12
    {ScriptOpSpinRotReg, 3},               // 0x13
    {ScriptOpTurnRotImm, 4},               // 0x14
    {ScriptOpTurnRotReg, 3},               // 0x15
    {ScriptOpUpdateTarget, 1},             // 0x16
    {ScriptOpIfTargetDistance, 4},         // 0x17
    {ScriptOpLoopBegin, 5},                // 0x18
    {ScriptOpLoopEnd, 1},                  // 0x19
    {ScriptOpGoto, 3},                     // 0x1A
    {ScriptOpGosub, 3},                    // 0x1B
    {ScriptOpReturn, 1},                   // 0x1C
    {ScriptOpSaveReturn, 2},               // 0x1D
    {ScriptOpRestoreReturn, 2},            // 0x1E
    {ScriptOpSetGravityScale, 3},          // 0x1F
    {func_800342C8, 3},                    // 0x20
    {ScriptOpSetJumpSpeed, 3},             // 0x21
    {ScriptOpJump, 5},                     // 0x22
    {ScriptOpSetBounce, 3},                // 0x23
    {ScriptOpSetHitPoints, 3},             // 0x24
    {ScriptOpSetAttack, 3},                // 0x25
    {func_8003482C, 3},                    // 0x26
    {ScriptOpPlaySound, 5},                // 0x27
    {ScriptOpUpdateSound, 6},              // 0x28
    {ScriptOpSetFacing, 3},                // 0x29
    {ScriptOpSetTurnRate, 4},              // 0x2A
    {ScriptOpIfAnimFrame, 4},              // 0x2B
    {ScriptOpIfFacing, 2},                 // 0x2C
    {ScriptOpSetAnimFlags, 2},             // 0x2D
    {ScriptOpRemove, 2},                   // 0x2E
    {ScriptOpIfFacingLedge, 1},            // 0x2F
    {ScriptOpPlaceOnLedge, 3},             // 0x30
    {ScriptOpIfPad, 6},                    // 0x31
    {ScriptOpIfTarget, 4},                 // 0x32
    {ScriptOpWait, 2},                     // 0x33
    {ScriptOpSetMoveSpeedY, 3},            // 0x34
    {ScriptOpSetTargetSpeedYImm, 3},       // 0x35
    {ScriptOpSetAccelY, 3},                // 0x36
    {ScriptOpSetDecelY, 3},                // 0x37
    {ScriptOpIfPathEndDistance, 5},        // 0x38
    {ScriptOpSetSpeedXImm, 3},             // 0x39
    {ScriptOpSetSpeedYImm, 3},             // 0x3A
    {ScriptOpSpawnChild, 5},               // 0x3B
    {ScriptOpWaitUntil, 2},                // 0x3C
    {ScriptOpIfPathFlag, 3},               // 0x3D
    {ScriptOpCallNative, 3},               // 0x3E
    {ScriptOpRandomBranch, 3},             // 0x3F
    {ScriptOpSetSquashStretch, 5},         // 0x40
    {ScriptOpSetTarget, 3},                // 0x41
    {ScriptOpIfTargetPathFlag, 3},         // 0x42
    {ScriptOpIfFallDistance, 4},           // 0x43
    {ScriptOpSetPropsFlags, 4},            // 0x44
    {ScriptOpIfSurface, 3},                // 0x45
    {ScriptOpRestartThread, 4},            // 0x46
    {ScriptOpSetAxisScale, 6},             // 0x47
    {ScriptOpWaitRandom, 3},               // 0x48
    {ScriptOpState, 3},                    // 0x49
    {ScriptOpSetVisible, 2},               // 0x4A
    {ScriptOpEntityVarGet, 4},             // 0x4B
    {ScriptOpEntityVarSetImm, 7},          // 0x4C
    {ScriptOpEntityVarSetReg, 4},          // 0x4D
    {ScriptOpEntityVarAddImm, 7},          // 0x4E
    {ScriptOpEntityVarAddReg, 4},          // 0x4F
    {ScriptOpEntityVarBitOpImm, 8},        // 0x50
    {ScriptOpEntityVarBitOpReg, 5},        // 0x51
    {ScriptOpIfEntityVar, 8},              // 0x52
    {ScriptOpIfEntityVarMask, 8},          // 0x53
    {ScriptOpSetSpriteMode, 2},            // 0x54
    {ScriptOpMove, 4},                     // 0x55
    {ScriptOpAddCollisionBoxImm, 13},      // 0x56
    {ScriptOpSetList, 2},                  // 0x57
    {ScriptOpSetAnimTime, 3},              // 0x58
    {ScriptOpGlobalVar, 8},                // 0x59
    {ScriptOpIfPoint, 4},                  // 0x5A
    {ScriptOpRegSetReg, 3},                // 0x5B
    {ScriptOpRegSetImm, 6},                // 0x5C
    {ScriptOpRegAddReg, 3},                // 0x5D
    {ScriptOpRegAddImm, 6},                // 0x5E
    {ScriptOpRegSubReg, 3},                // 0x5F
    {ScriptOpRegSubImm, 6},                // 0x60
    {ScriptOpRegAndReg, 3},                // 0x61
    {ScriptOpRegAndImm, 6},                // 0x62
    {ScriptOpRegOrReg, 3},                 // 0x63
    {ScriptOpRegOrImm, 6},                 // 0x64
    {ScriptOpRegXorReg, 3},                // 0x65
    {ScriptOpRegXorImm, 6},                // 0x66
    {ScriptOpRegNeg, 2},                   // 0x67
    {ScriptOpRegNot, 2},                   // 0x68
    {ScriptOpRegRandomReg, 3},             // 0x69
    {ScriptOpRegRandomImm, 6},             // 0x6A
    {ScriptOpIfRegReg, 4},                 // 0x6B
    {ScriptOpIfRegImm, 7},                 // 0x6C
    {ScriptOpRegLoadScriptByte, 3},        // 0x6D
    {ScriptOpAimAtEntity, 4},              // 0x6E
    {ScriptOpStartOrEndThread, 4},         // 0x6F
    {ScriptOpEditSpawnPoint, 4},           // 0x70
    {ScriptOpSetTargetSpeedZImm, 3},       // 0x71
    {ScriptOpSetPositionImm, 6},           // 0x72
    {ScriptOpSetTargetSpeedFromPad, 3},    // 0x73
    {ScriptOpSetPartScale, 5},             // 0x74
    {ScriptOpScatterParts, 9},             // 0x75
    {ScriptOpSetCameraFocus, 4},           // 0x76
    {ScriptOpDamage, 3},                   // 0x77
    {ScriptOpRespawnAtCheckpoint, 1},      // 0x78
    {ScriptOpStartScreenFeedbackPulse, 3}, // 0x79
    {ScriptOpSpawnParticlesInBox, 17},     // 0x7A
    {ScriptOpSpawnParticlesOutward, 17},   // 0x7B
    {ScriptOpSpawnParticlesOnShell, 17},   // 0x7C
    {ScriptOpSetPartVisible, 3},           // 0x7D
    {ScriptOpSetTargetSpeedXReg, 2},       // 0x7E
    {ScriptOpSetSpeedXReg, 2},             // 0x7F
    {ScriptOpSetTargetSpeedYReg, 2},       // 0x80
    {ScriptOpSetSpeedYReg, 2},             // 0x81
    {ScriptOpSkipString, 3},               // 0x82
    {ScriptOpSkipByte, 2},                 // 0x83
    {ScriptOpIfGlobal, 8},                 // 0x84
    {ScriptOpAddRigEnergy, 3},             // 0x85
    {ScriptOpSpawnPointId, 2},             // 0x86
    {ScriptOpSetSpriteParam, 6},           // 0x87
    {ScriptOpSetEntity, 3},                // 0x88
    {ScriptOpIfEntityExists, 2},           // 0x89
    {ScriptOpRegMulReg, 3},                // 0x8A
    {ScriptOpRegMulImm, 6},                // 0x8B
    {ScriptOpRegDivReg, 3},                // 0x8C
    {ScriptOpRegDivImm, 6},                // 0x8D
    {ScriptOpRegModReg, 3},                // 0x8E
    {ScriptOpRegModImm, 6},                // 0x8F
    {ScriptOpRegShrReg, 3},                // 0x90
    {ScriptOpRegShrImm, 6},                // 0x91
    {ScriptOpRegShlReg, 3},                // 0x92
    {ScriptOpRegShlImm, 6},                // 0x93
    {ScriptOpRegSin, 3},                   // 0x94
    {ScriptOpRigHeldImpact, 1},            // 0x95
    {ScriptOpIfSpawnPointInitialized, 1},  // 0x96
    {ScriptOpGetShakeProximity, 2},        // 0x97
    {ScriptOpCallRide, 3},                 // 0x98
    {ScriptOpSetSpriteScreen, 1},          // 0x99
    {ScriptOpIfHeldByRig, 2},              // 0x9A
    {ScriptOpClearLifeGlobals, 1},         // 0x9B
    {ScriptOpGetHudPosition, 1},           // 0x9C
    {ScriptOpTargetFirst, 6},              // 0x9D
    {ScriptOpSetTexAnim, 5},               // 0x9E
    {ScriptOpGetContactBox, 3},            // 0x9F
    {ScriptOpGetDistance3d, 3},            // 0xA0
    {ScriptOpRegAtan2, 4},                 // 0xA1
    {ScriptOpGetAnimFrame, 2},             // 0xA2
    {ScriptOpSetAnimSpeedReg, 2},          // 0xA3
    {ScriptOpTargetNearestEnemy, 1},       // 0xA4
    {ScriptOpSwitch, 0},                   // 0xA5
    {ScriptOpIfRegMask, 7},                // 0xA6
    {ScriptOpIfGlobalMask, 8},             // 0xA7
    {ScriptOpTargetNearest3d, 6},          // 0xA8
    {ScriptOpIfFacingSolidEdge, 0},        // 0xA9
    {ScriptOpPlaceOnSolidEdge, 3},         // 0xAA
    {ScriptOpSkipNext, 1},                 // 0xAB
    {ScriptOpTargetRandom, 6},             // 0xAC
    {ScriptOpSetTargetSpeedZReg, 1},       // 0xAD
    {ScriptOpIfSprite, 2},                 // 0xAE
    {ScriptOpGetPartPosition, 6},          // 0xAF
    {ScriptOpSetPositionReg, 3},           // 0xB0
    {ScriptOpGetFrameCount, 2},            // 0xB1
    {ScriptOpPlaceAtSpawnPoint, 4},        // 0xB2
    {ScriptOpGetSpawnPointDistance, 2},    // 0xB3
    {ScriptOpMemoryCard, 3},               // 0xB4
    {ScriptOpClearSurface, 2},             // 0xB5
    {ScriptOpSetMusicVolume, 2},           // 0xB6
    {ScriptOpBossHealthBar, 4},            // 0xB7
    {ScriptOpAddCollisionBoxReg, 6},       // 0xB8
    {ScriptOpSyncAnim, 2},                 // 0xB9
    {ScriptOpRumblePad, 4},                // 0xBA
    {ScriptOpGetTextCharFrame, 2},         // 0xBB
};

static u16 s_ScriptRemoveFlags[] = {
    ENTITY_REMOVE, ENTITY_REMOVE | ENTITY_NO_RESPAWN, ENTITY_NO_RESPAWN, 0};

// An entity variable: a member of EntityData, by its offset and width.
#define ENTITY_VAR(member)                                                     \
    {(u32)(&((EntityData*)0)->member), sizeof(((EntityData*)0)->member)}

static EntityVar s_EntityVars[] = {
    ENTITY_VAR(props.flags),                   // 0x00
    ENTITY_VAR(props.grabFlags),               // 0x01
    ENTITY_VAR(props.moveSpeed),               // 0x02
    ENTITY_VAR(props.moveSpeed),               // 0x03
    ENTITY_VAR(props.slopeSpeedNeg),           // 0x04
    ENTITY_VAR(props.slopeSpeedPos),           // 0x05
    ENTITY_VAR(props.accel),                   // 0x06
    ENTITY_VAR(props.decel),                   // 0x07
    ENTITY_VAR(props.accelY),                  // 0x08
    ENTITY_VAR(props.decelY),                  // 0x09
    ENTITY_VAR(props.jumpSpeed),               // 0x0A
    ENTITY_VAR(props.moveSpeedY),              // 0x0B
    ENTITY_VAR(props.targetPeriod),            // 0x0C
    ENTITY_VAR(props.targetTimer),             // 0x0D
    ENTITY_VAR(props.unk2C),                   // 0x0E
    ENTITY_VAR(props.gravityScale),            // 0x0F
    ENTITY_VAR(props.bounce),                  // 0x10
    ENTITY_VAR(props.hitPoints),               // 0x11
    ENTITY_VAR(props.attack),                  // 0x12
    ENTITY_VAR(props.height),                  // 0x13
    ENTITY_VAR(props.unk38),                   // 0x14
    ENTITY_VAR(props.hurtTimer),               // 0x15
    ENTITY_VAR(props.state),                   // 0x16
    ENTITY_VAR(props.facing),                  // 0x17
    ENTITY_VAR(props.facingAngle),             // 0x18
    ENTITY_VAR(props.velocity[0].speed),       // 0x19
    ENTITY_VAR(props.velocity[1].speed),       // 0x1A
    ENTITY_VAR(props.velocity[2].speed),       // 0x1B
    ENTITY_VAR(props.velocity[0].targetSpeed), // 0x1C
    ENTITY_VAR(props.velocity[1].targetSpeed), // 0x1D
    ENTITY_VAR(props.velocity[2].targetSpeed), // 0x1E
    ENTITY_VAR(props.fallDistance),            // 0x1F
    ENTITY_VAR(props.turnRate),                // 0x20
    ENTITY_VAR(props.clipCurrent),             // 0x21
    ENTITY_VAR(props.clipRequest),             // 0x22
    ENTITY_VAR(props.clipSlopeNeg),            // 0x23
    ENTITY_VAR(props.clipSlopePos),            // 0x24
    ENTITY_VAR(props.rot[0].accel),            // 0x25
    ENTITY_VAR(props.rot[1].accel),            // 0x26
    ENTITY_VAR(props.rot[2].accel),            // 0x27
    ENTITY_VAR(props.rot[0].maxSpeed),         // 0x28
    ENTITY_VAR(props.rot[1].maxSpeed),         // 0x29
    ENTITY_VAR(props.rot[2].maxSpeed),         // 0x2A
    ENTITY_VAR(props.rot[0].damping),          // 0x2B
    ENTITY_VAR(props.rot[1].damping),          // 0x2C
    ENTITY_VAR(props.rot[2].damping),          // 0x2D
    ENTITY_VAR(props.rot[0].speed),            // 0x2E
    ENTITY_VAR(props.rot[1].speed),            // 0x2F
    ENTITY_VAR(props.rot[2].speed),            // 0x30
    ENTITY_VAR(props.rot[0].target),           // 0x31
    ENTITY_VAR(props.rot[1].target),           // 0x32
    ENTITY_VAR(props.rot[2].target),           // 0x33
    ENTITY_VAR(props.rot[0].flags),            // 0x34
    ENTITY_VAR(props.rot[1].flags),            // 0x35
    ENTITY_VAR(props.rot[2].flags),            // 0x36
    ENTITY_VAR(props.rot[0].angle),            // 0x37
    ENTITY_VAR(props.rot[1].angle),            // 0x38
    ENTITY_VAR(props.rot[2].angle),            // 0x39
    ENTITY_VAR(props.axisScale[0]),            // 0x3A
    ENTITY_VAR(props.axisScale[1]),            // 0x3B
    ENTITY_VAR(props.axisScale[2]),            // 0x3C
    ENTITY_VAR(props.axisScaleTarget[0]),      // 0x3D
    ENTITY_VAR(props.axisScaleTarget[1]),      // 0x3E
    ENTITY_VAR(props.axisScaleTarget[2]),      // 0x3F
    ENTITY_VAR(props.axisScaleStep[0]),        // 0x40
    ENTITY_VAR(props.axisScaleStep[1]),        // 0x41
    ENTITY_VAR(props.axisScaleStep[2]),        // 0x42
    ENTITY_VAR(unk160[0]),                     // 0x43
    ENTITY_VAR(unk160[1]),                     // 0x44
    ENTITY_VAR(unk160[2]),                     // 0x45
    ENTITY_VAR(unk160[3]),                     // 0x46
    ENTITY_VAR(unk160[4]),                     // 0x47
    ENTITY_VAR(unk160[5]),                     // 0x48
    ENTITY_VAR(unk160[6]),                     // 0x49
    ENTITY_VAR(unk160[7]),                     // 0x4A
    ENTITY_VAR(unk160[8]),                     // 0x4B
    ENTITY_VAR(unk160[9]),                     // 0x4C
    ENTITY_VAR(unk160[10]),                    // 0x4D
    ENTITY_VAR(unk160[11]),                    // 0x4E
    ENTITY_VAR(pathState.y),                   // 0x4F
    ENTITY_VAR(props.oscAmplitude[0]),         // 0x50
    ENTITY_VAR(props.oscAmplitude[1]),         // 0x51
    ENTITY_VAR(props.oscAmplitude[2]),         // 0x52
    ENTITY_VAR(props.oscPhase[0]),             // 0x53
    ENTITY_VAR(props.oscPhase[1]),             // 0x54
    ENTITY_VAR(props.oscPhase[2]),             // 0x55
    ENTITY_VAR(props.oscStep[0]),              // 0x56
    ENTITY_VAR(props.oscStep[1]),              // 0x57
    ENTITY_VAR(props.oscStep[2]),              // 0x58
    ENTITY_VAR(props.velocity[0].oscOffset),   // 0x59
    ENTITY_VAR(props.velocity[1].oscOffset),   // 0x5A
    ENTITY_VAR(props.velocity[2].oscOffset),   // 0x5B
    ENTITY_VAR(pathState.slope),               // 0x5C
    ENTITY_VAR(pathState.angle),               // 0x5D
    ENTITY_VAR(list),                          // 0x5E
    ENTITY_VAR(variant),                       // 0x5F
    ENTITY_VAR(classId),                       // 0x60
    ENTITY_VAR(pathState.flags.half[0]),       // 0x61
    ENTITY_VAR(props.shadowWidth),             // 0x62
    ENTITY_VAR(props.shadowLength),            // 0x63
    ENTITY_VAR(props.prevFlags),               // 0x64
    ENTITY_VAR(flags.half[0]),                 // 0x65
    ENTITY_VAR(generation),                    // 0x66
    ENTITY_VAR(props.velocity[0].maxSpeed),    // 0x67
    ENTITY_VAR(props.velocity[1].maxSpeed),    // 0x68
    ENTITY_VAR(props.velocity[2].maxSpeed),    // 0x69
    ENTITY_VAR(props.velocity[0].speedAdd),    // 0x6A
    ENTITY_VAR(props.velocity[1].speedAdd),    // 0x6B
    ENTITY_VAR(props.velocity[2].speedAdd),    // 0x6C
    ENTITY_VAR(props.velocity[0].moveAdd),     // 0x6D
    ENTITY_VAR(props.velocity[1].moveAdd),     // 0x6E
    ENTITY_VAR(props.velocity[2].moveAdd),     // 0x6F
    ENTITY_VAR(props.velocity[0].motion),      // 0x70
    ENTITY_VAR(props.velocity[1].motion),      // 0x71
    ENTITY_VAR(props.velocity[2].motion),      // 0x72
    ENTITY_VAR(pathState.x),                   // 0x73
    ENTITY_VAR(pathState.z),                   // 0x74
    ENTITY_VAR(props.facingTarget),            // 0x75
    ENTITY_VAR(props.turnSpeed),               // 0x76
    ENTITY_VAR(props.heldImpactDamage),        // 0x77
    ENTITY_VAR(pathState.groundY),             // 0x78
    ENTITY_VAR(dropCount),                     // 0x79
    ENTITY_VAR(ignoreClass),                   // 0x7A
    ENTITY_VAR(pathState.distance),            // 0x7B
    ENTITY_VAR(target.distance),               // 0x7C
    ENTITY_VAR(pathState.flags.half[1]),       // 0x7D
    ENTITY_VAR(props.edgeFlags),               // 0x7E
    ENTITY_VAR(pathState.ceilingY),            // 0x7F
    ENTITY_VAR(pathState.pathIndex),           // 0x80
};

static CardSave s_CardSave = {0x61616161, 0, 1, {0}, 0x7A7A7A7A};

// Reads the next byte of the script stream into `dst`. The byte stays a u8
// until it is used, which leaves the ROM's second `andi 0xFF` at the use.
#define SCRIPT_READ8(dst) ((dst) = *g_ScriptPc, g_ScriptPc++)

// The stream readers are inline, not static: the handlers have them expanded,
// and GCC emits their out of line copies, which the natives call, after the
// last function of the file, in the order script.h declares them.
// ScriptReadU8 widens the byte on return, so its `andi 0xFF` comes right
// after the read instead of at the use (SCRIPT_READ8). ScriptReadS8 widens a
// signed byte: a u8 that receives it keeps the ROM's `lb` then `andi 0xFF`.
// ScriptReadU16 widens a u16 the same way; the mask folds away, but the copy
// it leaves is the second register ScriptOpSwitch holds its offset in.
inline s32 ScriptReadU8(void) {
    u8 value = *g_ScriptPc;

    g_ScriptPc++;
    return value;
}

inline s32 ScriptReadU16(void) {
    u8* cursor = g_ScriptPc;
    u16 value = cursor[0] | (cursor[1] << 8);

    g_ScriptPc = cursor + 2;
    return value;
}

inline u32 ScriptReadU32(void) {
    u8* cursor = g_ScriptPc;
    u32 value =
        cursor[0] | (cursor[1] << 8) | (cursor[2] << 16) | (cursor[3] << 24);

    g_ScriptPc = cursor + 4;
    return value;
}

inline s32 ScriptReadS8(void) {
    s32 value = (s8)*g_ScriptPc;
    g_ScriptPc++;
    return value;
}

inline s32 ScriptReadS16(void) {
    s32 lo = g_ScriptPc[0];
    s32 hi = (s8)g_ScriptPc[1];

    g_ScriptPc += 2;
    return lo | (hi << 8);
}

inline s32 ScriptReadS32(void) {
    u8* cursor = g_ScriptPc;
    s32 value =
        cursor[0] | (cursor[1] << 8) | (cursor[2] << 16) | (cursor[3] << 24);

    g_ScriptPc = cursor + 4;
    return value;
}

// Skips the instruction at g_ScriptPc.
inline void ScriptSkipInstruction(void) {
    if (*g_ScriptPc >= 0xBC) {
        g_ErrorCount++;
        return;
    }
    g_ScriptPc += s_ScriptOpcodes[*g_ScriptPc].size;
}

s32 ScriptOpTargetNearest(ScriptCtx* ctx) {
    s32 variant;
    s32 list;
    s32 classId;
    EntityData* data;
    Entity* other;

    variant = ScriptReadS8();
    list = ScriptReadS16();
    classId = ScriptReadS16();
    data = ctx->entity->data;
    //! @bug Both tests need `>=`: list 15 reads the word after g_EntityLists.
    //! Class 240 passes too, but is only compared and never matches.
    if (list > ENTITY_LIST_COUNT || classId > ACTOR_CLASS_COUNT) {
        return 0;
    }
    other = EntityFindNearest(ctx->entity, list, classId, variant);
    data->target.entity = other;
    if (other != NULL) {
        EntityData* otherData = other->data;

        data->target.generation = otherData->generation;
        data->props.targetTimer = data->props.targetPeriod;
        PathStateMeasure(
            &data->pathState, &otherData->pathState, &data->target);
    }
    return 1;
}

s32 ScriptOpTargetFirst(ScriptCtx* ctx) {
    s32 variant;
    s32 list;
    s32 classId;
    EntityData* data;
    Entity* other;

    variant = ScriptReadS8();
    list = ScriptReadS16();
    classId = ScriptReadS16();
    data = ctx->entity->data;
    //! @bug Both tests need `>=`, as in ScriptOpTargetNearest, and `list` has
    //! no lower bound: EntityListFindClass indexes g_EntityLists with a
    //! negative one.
    if (list > ENTITY_LIST_COUNT || classId > ACTOR_CLASS_COUNT) {
        return 0;
    }
    other = EntityListFindClass(list, classId, variant);
    data->target.entity = other;
    if (other != NULL) {
        EntityData* otherData = other->data;

        data->target.generation = otherData->generation;
        data->props.targetTimer = data->props.targetPeriod;
        PathStateMeasure(
            &data->pathState, &otherData->pathState, &data->target);
    }
    return 1;
}

s32 ScriptOpTargetNearest3d(ScriptCtx* ctx) {
    Entity* ent;
    EntityData* data;
    s32 variant;
    s32 list;
    s32 classId;
    Entity* other;

    variant = ScriptReadS8();
    list = ScriptReadS16();
    classId = ScriptReadS16();
    ent = ctx->entity;
    data = ent->data;
    //! @bug Both tests need `>=`, as in ScriptOpTargetNearest, and a `list`
    //! below -1 (-1 is every list) indexes below g_EntityLists in
    //! EntityFindNearest3d.
    if (list > ENTITY_LIST_COUNT || classId > ACTOR_CLASS_COUNT) {
        return 0;
    }
    other = EntityFindNearest3d(list, classId, variant, ent);
    data->target.entity = other;
    if (other != NULL) {
        EntityData* otherData = other->data;

        data->target.generation = otherData->generation;
        data->props.targetTimer = data->props.targetPeriod;
        PathStateMeasure(
            &data->pathState, &otherData->pathState, &data->target);
    }
    return 1;
}

s32 ScriptOpTargetRandom(ScriptCtx* ctx) {
    s32 variant;
    s32 list;
    s32 classId;
    EntityData* data;
    Entity* other;

    variant = ScriptReadS8();
    list = ScriptReadS16();
    classId = ScriptReadS16();
    data = ctx->entity->data;
    //! @bug Both tests need `>=`, as in ScriptOpTargetNearest, and a `list`
    //! below -1 (-1 is every list) indexes below g_EntityLists in
    //! EntityFindRandom.
    if (list > ENTITY_LIST_COUNT || classId > ACTOR_CLASS_COUNT) {
        return 0;
    }
    other = EntityFindRandom(list, classId, variant);
    data->target.entity = other;
    if (other != NULL) {
        EntityData* otherData = other->data;

        data->target.generation = otherData->generation;
        data->props.targetTimer = data->props.targetPeriod;
        PathStateMeasure(
            &data->pathState, &otherData->pathState, &data->target);
    }
    return 1;
}

s32 ScriptOpTargetNearestEnemy(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    Entity* other = EntityFindNearestEnemy(ctx->entity);

    data->target.entity = other;
    if (other != NULL) {
        EntityData* otherData = other->data;

        data->target.generation = otherData->generation;
        data->props.targetTimer = data->props.targetPeriod;
        PathStateMeasure(
            &data->pathState, &otherData->pathState, &data->target);
    }
    return 1;
}

s32 ScriptOpUpdateTarget(ScriptCtx* ctx) {
    EntityTargetUpdate(ctx->entity->data);
    return 1;
}

s32 ScriptOpIfTargetDistance(ScriptCtx* ctx) {
    u8 op;
    s32 value;
    EntityData* data;
    s8 result = 0;

    op = ScriptReadS8();
    value = FIXED(ScriptReadS16());
    data = ctx->entity->data;
    //! @bug Unlike the other target tests, this one does not check for a live
    //! target: with none (none found, or it died) it tests the last distance
    //! measured.
    switch (op) {
    case SCRIPT_CMP_LT:
        if (data->target.distance < value) {
            result = 1;
        }
        break;

    case SCRIPT_CMP_LE:
        if (data->target.distance <= value) {
            result = 1;
        }
        break;

    case SCRIPT_CMP_GT:
        if (data->target.distance > value) {
            result = 1;
        }
        break;

    case SCRIPT_CMP_GE:
        if (data->target.distance >= value) {
            result = 1;
        }
        break;

    default:
        return 1;
    }
    if (!result) {
        ScriptSkipInstruction();
    }
    return 1;
}

s32 ScriptOpNop(ScriptCtx* ctx) { return 1; }

// Tests the height above the path's ground (0 on a solid).
s32 ScriptOpIfHeightAboveGround(ScriptCtx* ctx) {
    u8 op;
    s32 value;
    EntityData* data;
    s32 dist;
    s8 result;

    op = ScriptReadS8();
    value = FIXED(ScriptReadS16());
    data = ctx->entity->data;
    if (data->props.flags & PROPS_ON_SOLID) {
        dist = 0;
    } else {
        dist = data->pathState.groundY - data->pathState.y;
    }
    result = 0;
    switch (op) {
    case SCRIPT_TEST_IN_AIR:
        if (!(data->props.flags & (PROPS_ON_GROUND | PROPS_ON_SOLID))) {
            result = 1;
        }
        break;

    case SCRIPT_TEST_ON_GROUND:
        if (data->props.flags & (PROPS_ON_GROUND | PROPS_ON_SOLID)) {
            result = 1;
        }
        break;

    case SCRIPT_CMP_LT:
        if (dist < value) {
            result = 1;
        }
        break;

    case SCRIPT_CMP_LE:
        if (dist <= value) {
            result = 1;
        }
        break;

    case SCRIPT_CMP_GT:
        if (dist > value) {
            result = 1;
        }
        break;

    case SCRIPT_CMP_GE:
        if (dist >= value) {
            result = 1;
        }
        break;
    }
    if (!result) {
        ScriptSkipInstruction();
    }
    return 1;
}

s32 ScriptOpSetAnimSpeedImm(ScriptCtx* ctx) {
    s32 value = ScriptReadS16();
    EntityData* data = ctx->entity->data;

    data->animSpeed = value;
    return 1;
}

s32 ScriptOpSetAnimSpeedReg(ScriptCtx* ctx) {
    u8 index;
    EntityData* data;

    SCRIPT_READ8(index);
    data = ctx->entity->data;
    data->animSpeed = ctx->regs[index];
    return 1;
}

// Tests the path distance to the nearest link down (PathDropDistance) ahead of
// the facing (SCRIPT_TEST_AHEAD), behind it (SCRIPT_TEST_BEHIND) or either
// way. With PATH_DROP_END in the comparison byte, the path's end counts as one.
s32 ScriptOpIfDropDistance(ScriptCtx* ctx) {
    u8 kind;
    s32 flags;
    u8 op;
    s32 value;
    EntityData* data;
    s32 dist;
    s8 result;
    s32 mode;

    SCRIPT_READ8(kind);
    flags = ScriptReadU8();
    op = flags & 0x7F;
    value = FIXED(ScriptReadS16());
    data = ctx->entity->data;
    mode = flags & PATH_DROP_END;
    if (kind == SCRIPT_TEST_AHEAD) {
        if (data->props.facing == -1) {
            dist = PathDropDistance(&data->pathState, mode | PATH_DROP_BACK);
        } else {
            dist = PathDropDistance(&data->pathState, mode | PATH_DROP_FORWARD);
        }
    } else if (kind == SCRIPT_TEST_BEHIND) {
        if (data->props.facing == -1) {
            dist = PathDropDistance(&data->pathState, mode | PATH_DROP_FORWARD);
        } else {
            dist = PathDropDistance(&data->pathState, mode | PATH_DROP_BACK);
        }
    } else {
        dist = PathDropDistance(
            &data->pathState, mode | PATH_DROP_BACK | PATH_DROP_FORWARD);
    }
    result = 0;
    switch (op) {
    case SCRIPT_CMP_LT:
        if (dist < value) {
            result = 1;
        }
        break;

    case SCRIPT_CMP_LE:
        if (dist <= value) {
            result = 1;
        }
        break;

    case SCRIPT_CMP_GT:
        if (dist > value) {
            result = 1;
        }
        break;

    case SCRIPT_CMP_GE:
        if (dist >= value) {
            result = 1;
        }
        break;
    }
    g_ScriptGlobals.vars.testDistance = dist;
    if (!result) {
        ScriptSkipInstruction();
    }
    return 1;
}

s32 ScriptOpIfPathEndDistance(ScriptCtx* ctx) {
    u8 kind;
    u8 op;
    s32 value;
    EntityData* data;
    s32 dist;
    s8 result;

    SCRIPT_READ8(kind);
    op = ScriptReadU8();
    value = FIXED(ScriptReadS16());
    data = ctx->entity->data;
    if (kind == SCRIPT_TEST_AHEAD) {
        if (data->props.facing == -1) {
            dist = PathEndDistance(&data->pathState, PATH_END_FIRST);
        } else {
            dist = PathEndDistance(&data->pathState, PATH_END_LAST);
        }
    } else if (kind == SCRIPT_TEST_BEHIND) {
        if (data->props.facing == -1) {
            dist = PathEndDistance(&data->pathState, PATH_END_LAST);
        } else {
            dist = PathEndDistance(&data->pathState, PATH_END_FIRST);
        }
    } else {
        dist = PathEndDistance(&data->pathState, PATH_END_NEAREST);
    }
    result = 0;
    switch (op) {
    case SCRIPT_CMP_LT:
        if (dist < value) {
            result = 1;
        }
        break;

    case SCRIPT_CMP_LE:
        if (dist <= value) {
            result = 1;
        }
        break;

    case SCRIPT_CMP_GT:
        if (dist > value) {
            result = 1;
        }
        break;

    case SCRIPT_CMP_GE:
        if (dist >= value) {
            result = 1;
        }
        break;
    }
    g_ScriptGlobals.vars.testDistance = dist;
    if (!result) {
        ScriptSkipInstruction();
    }
    return 1;
}

s32 ScriptOpSyncAnim(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    s32 which = ScriptReadS8();
    EntityData* data;
    EntityData* otherData;
    Entity* other;

    data = ent->data;
    other = ScriptSelectEntity(ent, which);
    if (ent->flagsKind.half[1] != ENTITY_KIND_MODEL || other == NULL ||
        other->flagsKind.half[1] != ent->flagsKind.half[1]) {
        return 1;
    }
    otherData = other->data;
    data->animFlags = otherData->animFlags;
    data->animTime = otherData->animCurTime;
    data->animSpeed = otherData->animSpeed;
    return 1;
}

// A model takes the clips to play on flat ground and on either slope (each a
// register with SCRIPT_CLIP_REG), restarting its animation if the one it plays
// changes; a sprite takes sprite table slot `index`, or register `indexReg`'s.
s32 ScriptOpSetAnim(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    EntityData* data = ent->data;
    s32 request;
    s32 slopeNeg;
    s32 slopePos;
    u16 index;
    u16 indirect;
    u16 indexReg;
    Particle* node;

    if (ent->flagsKind.half[1] != ENTITY_KIND_SPRITE) {
        request = ScriptReadU16();
        slopeNeg = ScriptReadU16();
        slopePos = ScriptReadU16();
        if (request & SCRIPT_CLIP_REG) {
            request = ctx->regs[request & 0x3FFF];
        }
        if (slopeNeg & SCRIPT_CLIP_REG) {
            slopeNeg = ctx->regs[slopeNeg & 0x3FFF];
        }
        if (slopePos & SCRIPT_CLIP_REG) {
            slopePos = ctx->regs[slopePos & 0x3FFF];
        }
        if (data->props.clipRequest == data->props.clipCurrent) {
            if (data->props.clipCurrent != request) {
                data->animTime = 0;
                data->animCurTime = 0;
            }
        } else if (data->props.clipSlopeNeg == data->props.clipCurrent) {
            if (data->props.clipCurrent != slopeNeg) {
                data->animTime = 0;
                data->animCurTime = 0;
            }
        } else if (data->props.clipSlopePos == data->props.clipCurrent &&
                   data->props.clipSlopePos != slopePos) {
            data->animTime = 0;
            data->animCurTime = 0;
        }
        data->props.clipRequest = request;
        data->props.clipSlopeNeg = slopeNeg;
        data->props.clipSlopePos = slopePos;
        data->animSpeed = 0x100;
        data->animFlags &= ~ANIM_ENDED;
    } else {
        index = ScriptReadU16();
        indirect = ScriptReadU16();
        indexReg = ScriptReadU16();
        if (indirect != 0) {
            index = ctx->regs[indexReg];
        }
        node = ent->sprite;
        if (node != NULL) {
            SpriteInit(node->sprite, index);
            node->flags |= PARTICLE_LOOP;
            node->sprite->scale = data->props.scale;
        }
    }
    return 1;
}

// Puts the frame the clip or sprite is at (SCRIPT_ANIM_CURRENT) or its frame
// count into register `dst & 0x7F`.
s32 ScriptOpGetAnimFrame(ScriptCtx* ctx) {
    u8 dst = ScriptReadU8();
    Entity* ent = ctx->entity;
    EntityData* data;
    Particle* node;

    switch (ent->flagsKind.half[1]) {
    case ENTITY_KIND_MODEL:
        data = ent->data;
        if (dst & SCRIPT_ANIM_CURRENT) {
            ctx->regs[dst & 0x7F] = data->animTime >> 8;
        } else {
            ctx->regs[dst & 0x7F] = data->clip->frameCount;
        }
        break;

    case ENTITY_KIND_SPRITE:
        node = ent->sprite;
        if (node != NULL) {
            if (dst & SCRIPT_ANIM_CURRENT) {
                ctx->regs[dst & 0x7F] = node->sprite->framePos >> 8;
            } else {
                ctx->regs[dst & 0x7F] = node->sprite->sheet->frameCount;
            }
        }
        break;
    }
    return 1;
}

s32 ScriptOpGetSlope(ScriptCtx* ctx) {
    s32 index = ScriptReadU8();
    EntityData* data = ctx->entity->data;
    s32 value;

    if (data->props.flags & PROPS_ON_GROUND) {
        if (data->props.facing == -1) {
            value = -data->pathState.slope & 0xFFF;
        } else {
            value = data->pathState.slope & 0xFFF;
        }
    } else {
        value = 0;
    }
    ctx->regs[index] = value;
    return 1;
}

// Tests whether the entity is on path `path`, and at its point `point` unless
// that is negative.
s32 EntityIsOnPath(Entity* ent, s32 path, s32 point) {
    EntityData* data;

    data = ent->data;
    if ((data->pathState.pathIndex == path) &&
        ((point < 0) || (data->pathState.point == point))) {
        return 1;
    }
    return 0;
}

s32 ScriptOpIfOnPath(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    u8 mode;
    s32 path;
    s16 point;
    s8 result = 0;

    SCRIPT_READ8(mode);
    path = ScriptReadU8();
    point = ScriptReadU16();
    switch (mode) {
    case SCRIPT_TEST_ON_PATH:
        if (EntityIsOnPath(ent, path, point)) {
            result = 1;
        }
        break;

    case SCRIPT_TEST_OFF_PATH:
        if (!EntityIsOnPath(ent, path, point)) {
            result = 1;
        }
        break;
    }
    if (!result) {
        ScriptSkipInstruction();
    }
    return 1;
}

s32 ScriptOpIfTargetSamePath(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    EntityData* other;
    u8 op;
    s8 result;

    op = *g_ScriptPc;
    // The other three operand bytes are unused.
    g_ScriptPc += 4;
    result = 0;
    if (data->target.entity != NULL) {
        other = data->target.entity->data;
        if (other->generation == data->target.generation) {
            switch (op) {
            case SCRIPT_TEST_TARGET_SAME_PATH:
                if (data->pathState.pathIndex == other->pathState.pathIndex) {
                    result = 1;
                }
                break;

            case SCRIPT_TEST_TARGET_OTHER_PATH:
                if (data->pathState.pathIndex != other->pathState.pathIndex) {
                    result = 1;
                }
                break;
            }
        }
    }
    if (!result) {
        ScriptSkipInstruction();
    }
    return 1;
}

s32 ScriptOpSetMoveSpeed(ScriptCtx* ctx) {
    s32 value = ScriptReadS16();
    EntityData* data = ctx->entity->data;

    data->props.moveSpeed = FIXED(value);
    return 1;
}

s32 ScriptOpSetSlopeSpeeds(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;

    data->props.slopeSpeedNeg = ScriptReadS16();
    data->props.slopeSpeedPos = ScriptReadS16();
    return 1;
}

s32 ScriptOpSetAccel(ScriptCtx* ctx) {
    s32 value = ScriptReadS16();
    EntityData* data = ctx->entity->data;

    data->props.accel = FIXED(value);
    return 1;
}

s32 ScriptOpSetDecel(ScriptCtx* ctx) {
    s32 value = ScriptReadS16();
    EntityData* data = ctx->entity->data;

    data->props.decel = FIXED(value);
    return 1;
}

// Sets the x target speed to `factor` 256ths of moveSpeed, along the facing on
// a path.
void EntityPropsSetTargetSpeedX(EntityProps* props, s32 factor) {
    s32 value = (props->moveSpeed * factor) >> 8;

    if ((props->flags & PROPS_ON_PATH) && (props->facing != 1)) {
        props->velocity[0].targetSpeed = -value;
    } else {
        props->velocity[0].targetSpeed = value;
    }
    props->flags |= PROPS_DRIVE_X;
}

s32 ScriptOpSetTargetSpeedXImm(ScriptCtx* ctx) {
    s32 value = ScriptReadS16();
    EntityData* data = ctx->entity->data;

    EntityPropsSetTargetSpeedX(&data->props, value);
    return 1;
}

s32 ScriptOpSetTargetSpeedXReg(ScriptCtx* ctx) {
    u8 index = *g_ScriptPc;
    EntityData* data;

    g_ScriptPc++;
    data = ctx->entity->data;
    EntityPropsSetTargetSpeedX(&data->props, ctx->regs[index]);
    return 1;
}

s32 ScriptOpSetSpeedXReg(ScriptCtx* ctx) {
    u8 index;
    EntityData* data;

    SCRIPT_READ8(index);
    data = ctx->entity->data;
    EntityPropsSetTargetSpeedX(&data->props, ctx->regs[index]);
    data->props.velocity[0].speed = data->props.velocity[0].targetSpeed;
    return 1;
}

s32 ScriptOpSetSpeedXImm(ScriptCtx* ctx) {
    s32 value = ScriptReadS16();
    EntityData* data = ctx->entity->data;

    EntityPropsSetTargetSpeedX(&data->props, value);
    data->props.velocity[0].speed = data->props.velocity[0].targetSpeed;
    return 1;
}

s32 ScriptOpSetTargetSpeedZImm(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    s32 product;

    product = data->props.moveSpeed * ScriptReadS16();
    data->props.flags |= PROPS_DRIVE_Z;
    data->props.velocity[2].targetSpeed = product >> 8;
    return 1;
}

s32 ScriptOpSetTargetSpeedZReg(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    s32 value;

    // Operand and result share value: dying twice, it gets the ROM's $v1.
    value = ctx->regs[ScriptReadU8()];
    value = data->props.moveSpeed * value >> 8;
    data->props.flags |= PROPS_DRIVE_Z;
    data->props.velocity[2].targetSpeed = value;
    return 1;
}

// Moves the entity by the operand (a register with SCRIPT_REG) along its path
// (AXIS_X), in y or in z.
s32 ScriptOpMove(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    u8 op = ScriptReadU8();
    s32 value = ScriptReadS16();
    EntityData* data = ent->data;

    if (op & SCRIPT_REG) {
        value = ctx->regs[value];
    } else {
        value <<= 12;
    }
    switch (op & 0xF) {
    case AXIS_X:
        PathMove(&data->pathState, value, data->props.width);
        break;

    case AXIS_Y:
        data->pathState.y += value;
        ent->matrix.t[1] += value;
        break;

    case AXIS_Z:
        data->pathState.z += value;
        break;
    }
    return 1;
}

void EntityRotSet(Entity* ent, u8 which, s16 value) {
    EntityData* data = ent->data;
    RotAxis* axis;

    switch (which) {
    case AXIS_X:
        axis = &data->props.rot[0];
        break;
    case AXIS_Y:
        axis = &data->props.rot[1];
        break;
    case AXIS_Z:
        axis = &data->props.rot[2];
        break;
    default:
        g_ErrorCount++;
        return;
    }
    axis->target = value;
    axis->angle = value;
    axis->flags &= ~ROT_SPIN;
}

s32 ScriptOpSetRotImm(ScriptCtx* ctx) {
    u8 which;
    s32 value;

    SCRIPT_READ8(which);
    value = ScriptReadS16();
    EntityRotSet(ctx->entity, which, value);
    return 1;
}

s32 ScriptOpSetRotReg(ScriptCtx* ctx) {
    u8 which;
    u8 index;

    SCRIPT_READ8(which);
    SCRIPT_READ8(index);
    EntityRotSet(ctx->entity, which, ctx->regs[index]);
    return 1;
}

void EntityRotAdd(Entity* ent, u8 which, s16 value) {
    EntityData* data = ent->data;
    RotAxis* axis;

    switch (which) {
    case AXIS_X:
        axis = &data->props.rot[0];
        break;
    case AXIS_Y:
        axis = &data->props.rot[1];
        break;
    case AXIS_Z:
        axis = &data->props.rot[2];
        break;
    default:
        g_ErrorCount++;
        return;
    }
    axis->target += value;
    axis->angle += value;
}

s32 ScriptOpAddRotImm(ScriptCtx* ctx) {
    u8 which;
    s32 value;

    SCRIPT_READ8(which);
    value = ScriptReadS16();
    EntityRotAdd(ctx->entity, which, value);
    return 1;
}

s32 ScriptOpAddRotReg(ScriptCtx* ctx) {
    u8 which;
    u8 index;

    SCRIPT_READ8(which);
    SCRIPT_READ8(index);
    EntityRotAdd(ctx->entity, which, ctx->regs[index]);
    return 1;
}

void EntityRotSpin(Entity* ent, u8 which, s16 value) {
    EntityData* data = ent->data;
    RotAxis* axis;

    switch (which) {
    case AXIS_X:
        axis = &data->props.rot[0];
        break;
    case AXIS_Y:
        axis = &data->props.rot[1];
        break;
    case AXIS_Z:
        axis = &data->props.rot[2];
        break;
    default:
        g_ErrorCount++;
        return;
    }
    axis->flags |= ROT_SPIN;
    axis->target = value;
}

s32 ScriptOpSpinRotImm(ScriptCtx* ctx) {
    u8 which;
    s32 value;

    SCRIPT_READ8(which);
    value = ScriptReadS16();
    EntityRotSpin(ctx->entity, which, value);
    return 1;
}

s32 ScriptOpSpinRotReg(ScriptCtx* ctx) {
    u8 which;
    u8 index;

    SCRIPT_READ8(which);
    SCRIPT_READ8(index);
    EntityRotSpin(ctx->entity, which, ctx->regs[index]);
    return 1;
}

void EntityRotTurn(Entity* ent, u8 which, s16 value) {
    EntityData* data = ent->data;
    RotAxis* axis;

    switch (which) {
    case AXIS_X:
        axis = &data->props.rot[0];
        break;
    case AXIS_Y:
        axis = &data->props.rot[1];
        break;
    case AXIS_Z:
        axis = &data->props.rot[2];
        break;
    default:
        g_ErrorCount++;
        return;
    }
    axis->flags &= ~ROT_SPIN;
    axis->target = value;
}

s32 ScriptOpTurnRotImm(ScriptCtx* ctx) {
    u8 which;
    s32 value;

    SCRIPT_READ8(which);
    value = ScriptReadS16();
    EntityRotTurn(ctx->entity, which, value);
    return 1;
}

s32 ScriptOpTurnRotReg(ScriptCtx* ctx) {
    u8 which;
    u8 index;

    SCRIPT_READ8(which);
    SCRIPT_READ8(index);
    EntityRotTurn(ctx->entity, which, ctx->regs[index]);
    return 1;
}

// Starts a loop at the next instruction: ScriptOpLoopEnd jumps back to it
// while the count lasts (a base plus a random part).
s32 ScriptOpLoopBegin(ScriptCtx* ctx) {
    s16 count = ScriptReadU16();
    u16 range = ScriptReadU16();

    if (range != 0) {
        count += RngBelow(range);
    }
    ctx->loopCount = count;
    ctx->loopStart = g_ScriptPc;
    return 1;
}

s32 ScriptOpLoopEnd(ScriptCtx* ctx) {
    if (ctx->loopStart == NULL) {
        g_ScriptPc = NULL;
        return 0;
    }
    //! @bug It decrements before it tests: a count of 0 runs the loop 65536
    //! times.
    if (--ctx->loopCount != 0) {
        g_ScriptPc = ctx->loopStart;
    } else {
        ctx->loopStart = NULL;
    }
    return 1;
}

s32 ScriptOpGoto(ScriptCtx* ctx) {
    s32 lo = g_ScriptPc[0];
    s32 hi = g_ScriptPc[1];

    g_ScriptPc += 2;
    g_ScriptPc = ctx->base + (lo | (hi << 8));
    return 1;
}

// Calls the subroutine at an offset from `base`. `returnPc` holds a single
// return address and a call while it is set ends the thread; scripts nest
// calls through ScriptOpSaveReturn and ScriptOpRestoreReturn, which move it to
// a register and back.
s32 ScriptOpGosub(ScriptCtx* ctx) {
    u16 offset;

    if (ctx->returnPc != NULL) {
        g_ScriptPc = NULL;
        return 0;
    }
    offset = ScriptReadU16();
    ctx->returnPc = g_ScriptPc;
    g_ScriptPc = ctx->base + offset;
    return 1;
}

s32 ScriptOpReturn(ScriptCtx* ctx) {
    u8* saved = ctx->returnPc;

    if (saved == NULL) {
        g_ScriptPc = NULL;
        return 0;
    }
    g_ScriptPc = saved;
    ctx->returnPc = NULL;
    return 1;
}

// Moves the return address of the pending call into a register, which frees
// `returnPc` for a nested call.
s32 ScriptOpSaveReturn(ScriptCtx* ctx) {
    s32 index = ScriptReadS8();

    ctx->regs[index] = (s32)ctx->returnPc;
    ctx->returnPc = NULL;
    return 1;
}

s32 ScriptOpRestoreReturn(ScriptCtx* ctx) {
    s32 index = ScriptReadS8();

    ctx->returnPc = (u8*)ctx->regs[index];
    return 1;
}

s32 ScriptOpSetGravityScale(ScriptCtx* ctx) {
    s32 value = ScriptReadS16();
    EntityData* data = ctx->entity->data;

    data->props.gravityScale = value;
    return 1;
}

s32 func_800342C8(ScriptCtx* ctx) {
    s32 value = ScriptReadS16();
    EntityData* data = ctx->entity->data;

    data->props.unk2C = value;
    return 1;
}

s32 ScriptOpSetJumpSpeed(ScriptCtx* ctx) {
    s32 value = ScriptReadS16();
    EntityData* data = ctx->entity->data;

    data->props.jumpSpeed = FIXED(value);
    return 1;
}

// Sets the y speed to a factor of jumpSpeed in 256ths (random between the two
// operands when they differ), unless the entity already rises faster (y grows
// down).
s32 ScriptOpJump(ScriptCtx* ctx) {
    s32 value = ScriptReadS16();
    s32 max = ScriptReadS16();
    EntityData* data = ctx->entity->data;

    if (max != value) {
        value = RngRange(value, max);
    }
    value *= data->props.jumpSpeed >> 8;
    if (value < data->props.velocity[1].speed) {
        data->props.velocity[1].speed = value;
    }
    return 1;
}

s32 ScriptOpSetBounce(ScriptCtx* ctx) {
    s32 value = ScriptReadS16();
    EntityData* data = ctx->entity->data;

    data->props.bounce = value;
    return 1;
}

s32 ScriptOpSetHitPoints(ScriptCtx* ctx) {
    s32 value = ScriptReadS16();
    EntityData* data = ctx->entity->data;

    data->props.hitPoints = value;
    return 1;
}

s32 ScriptOpSetAttack(ScriptCtx* ctx) {
    s32 value = ScriptReadS16();
    EntityData* data = ctx->entity->data;

    data->props.attack = value;
    return 1;
}

// Scales y toward `factor` 256ths of props.scale and x and z toward its
// inverse (0x10000 / y). `rate` is the share of each difference stepped per
// tick (0x1000 all of it).
s32 ScriptOpSetSquashStretch(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    s16 value;
    s16 inverse;
    s16 factor;
    s16 rate;
    s32 x;
    s32 y;
    s32 z;

    factor = ScriptReadS16();
    value = (factor * data->props.scale) >> 8;
    //! @bug A factor of 0, or too small for the scale, makes `value` 0, and
    //! the division traps on GCC's `break 7`.
    inverse = 0x10000 / value;
    rate = ScriptReadS16();
    x = ((inverse - data->props.axisScale[0]) * rate) >> 12;
    y = ((value - data->props.axisScale[1]) * rate) >> 12;
    z = ((inverse - data->props.axisScale[2]) * rate) >> 12;
    if (x < 0) {
        x = -x;
    }
    if (y < 0) {
        y = -y;
    }
    if (z < 0) {
        z = -z;
    }
    data->props.axisScaleStep[0] = x;
    data->props.axisScaleTarget[0] = inverse;
    data->props.axisScaleTarget[1] = value;
    data->props.axisScaleTarget[2] = inverse;
    data->props.axisScaleStep[1] = y;
    data->props.axisScaleStep[2] = z;
    return 1;
}

// Scales the axes of `mask` (AXIS_* bits) toward `value` 256ths of
// props.scale, by `rate` (0x1000 is 1.0) of the difference a tick; rate 0
// sets the scale at once.
s32 ScriptOpSetAxisScale(ScriptCtx* ctx) {
    EntityData* data;
    u8 mask;
    s16 value;
    s16 rate;
    s16 start[3];
    s16 delta;
    s32 i;

    mask = ScriptReadU8();
    data = ctx->entity->data;
    value = (ScriptReadS16() * data->props.scale) >> 8;
    rate = ScriptReadS16();
    if (rate != 0) {
        start[0] = data->props.axisScale[0];
        start[1] = data->props.axisScale[1];
        start[2] = data->props.axisScale[2];
    } else {
        start[0] = value;
        start[1] = value;
        start[2] = value;
    }
    for (i = 0; i < 3; i++) {
        if ((mask >> i) & 1) {
            delta = ((value - data->props.axisScale[i]) * rate) >> 12;
            if (delta < 0) {
                delta = -delta;
            }
            data->props.axisScaleStep[i] = delta;
            data->props.axisScaleTarget[i] = value;
            data->props.axisScale[i] = start[i];
        }
    }
    return 1;
}

// Sets the scale of part `index` of the entity's parts: the AXIS_* flags pick
// scaleXY.half[0], scaleXY.half[1] and scaleZ, and SCRIPT_REG takes the value
// from a register.
s32 ScriptOpSetPartScale(ScriptCtx* ctx) {
    u8 index;
    u8 flags;
    u16 value;
    Entity* ent;
    Entity* part;

    index = ScriptReadU8();
    flags = ScriptReadU8();
    value = ScriptReadU16();
    ent = ctx->entity;
    if (flags & SCRIPT_REG) {
        value = ctx->regs[value];
        flags &= ~SCRIPT_REG;
    }
    part = ent->parts;
    while (index-- != 0) {
        if (part == NULL) {
            break;
        }
        part = part->next;
    }
    if (part == NULL) {
        g_ErrorCount++;
        return 1;
    }
    if (flags & AXIS_X) {
        part->scaleXY.half[0] = value;
    }
    if (flags & AXIS_Y) {
        part->scaleXY.half[1] = value;
    }
    if (flags & AXIS_Z) {
        part->scaleZ = value;
    }
    return 1;
}

s32 ScriptOpSetPartVisible(ScriptCtx* ctx) {
    Entity* part = ctx->entity->parts;
    u8 index;
    u8 mode;

    index = ScriptReadU8();
    mode = ScriptReadU8();
    while (index-- != 0) {
        if (part == NULL) {
            return 1;
        }
        part = part->next;
    }
    if (part == NULL) {
        return 1;
    }
    switch (mode) {
    case SCRIPT_PART_HIDE:
        part->flagsKind.half[0] |= PART_HIDE;
        break;

    case SCRIPT_PART_SHOW:
        part->flagsKind.half[0] &= ~PART_HIDE;
        break;
    }
    return 1;
}

s32 func_8003482C(ScriptCtx* ctx) {
    s32 value = ScriptReadS16();
    EntityData* data = ctx->entity->data;

    data->props.unk38 = value;
    return 1;
}

s32 SfxVolumeFromEntity(ScriptCtx* ctx) {
    VECTOR delta;
    EntityData* data = ctx->entity->data;
    s32 value;

    delta.vx = (data->pathState.x - g_CameraPosition[0]) >> 12;
    delta.vy = (data->pathState.y - g_CameraPosition[1]) >> 12;
    delta.vz = (data->pathState.z - g_CameraPosition[2]) >> 12;
    value = ApproxDist3d(&delta) - 4000;
    if (value < 0) {
        value = 0;
    }
    if (value > 0x4000) {
        value = 0x4000;
    }
    value = 0x3FFF - (value * 0x3FFF >> 14);
    if (value > 0x3FFF) {
        value = 0x3FFF;
    }
    if (value < 0) {
        value = 0;
    }
    return value;
}

s32 SfxPanFromEntity(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    s32 value = ((data->screenX - g_Screen.centerX) >> 2) + 0x40;

    if (value < 0x20) {
        value = 0x20;
    }
    if (value >= 0x60) {
        value = 0x5F;
    }
    return value;
}

// Plays sound `id` from the entity's place and keeps the voice in register
// `flags & 0xF`, with the SCRIPT_SOUND_* flags. `volumeIndex` names a register
// that scales the volume (0x10000 is 1.0), or is SCRIPT_NO_REG.
s32 ScriptOpPlaySound(ScriptCtx* ctx) {
    s32 id;
    s32 flags;
    s32 volumeIndex;
    s32 volume;
    s32 pan;
    s32 voice;
    s32 playFlags;

    id = ScriptReadU16();
    flags = ScriptReadU8();
    volumeIndex = ScriptReadU8();
    if (flags & SCRIPT_SOUND_CENTERED) {
        volume = SFX_VOLUME_FULL;
        pan = SFX_PAN_CENTER;
    } else {
        volume = SfxVolumeFromEntity(ctx);
        pan = SfxPanFromEntity(ctx);
    }
    if (volumeIndex != SCRIPT_NO_REG) {
        volume = (volume * ctx->regs[volumeIndex]) >> 16;
    }
    playFlags = SFX_NOT_POSITIONAL;
    if (flags & SCRIPT_SOUND_POSITIONAL) {
        playFlags = 0;
    }
    if (volume <= 0 && !(flags & SCRIPT_SOUND_NO_VOICE)) {
        volume = 1;
    }
    if (flags & SCRIPT_SOUND_ID_REG) {
        id = ctx->regs[id];
    }
    if (volume != 0) {
        voice = SfxPlayVoice(id, volume, pan, playFlags);
    } else {
        voice = -1;
    }
    //! @bug The mask lets register 15 through, which is `entity`, as in
    //! ScriptOpSpawnPointId.
    if (!(flags & SCRIPT_SOUND_NO_VOICE)) {
        ctx->regs[flags & 0xF] = voice;
    }
    return 1;
}

// Sets the volume, pan and pitch of the voice in register `flags & 0xF`, if it
// still plays `id` (SCRIPT_SOUND_CENTERED, SCRIPT_SOUND_ID_REG and
// `volumeIndex` as in ScriptOpPlaySound); `pitch` names a register that scales
// the frequency (0x10000 is 1.0), or is SCRIPT_NO_REG.
s32 ScriptOpUpdateSound(ScriptCtx* ctx) {
    s32 id;
    s32 flags;
    s32 volumeIndex;
    s32 volume;
    s32 pan;
    s32 pitch;

    id = ScriptReadU16();
    flags = ScriptReadS8();
    volumeIndex = ScriptReadU8();
    pitch = ScriptReadU8();
    if (flags & SCRIPT_SOUND_CENTERED) {
        volume = SFX_VOLUME_FULL;
        pan = SFX_PAN_CENTER;
    } else {
        volume = SfxVolumeFromEntity(ctx);
        pan = SfxPanFromEntity(ctx);
    }
    if (volumeIndex != SCRIPT_NO_REG) {
        volume = (volume * ctx->regs[volumeIndex]) >> 16;
    }
    if (pitch == SCRIPT_NO_REG) {
        pitch = SFX_PITCH_NORMAL;
    } else {
        pitch = (ctx->regs[pitch] >> 9) - 1;
    }
    if (volume <= 0) {
        volume = 1;
    }
    if (flags & SCRIPT_SOUND_ID_REG) {
        id = ctx->regs[id];
    }
    SfxVoiceUpdate(ctx->regs[flags & 0xF], id, volume, pan, pitch);
    return 1;
}

// SCRIPT_FACE_ANGLE, whose angle is in register `index`, stays as the facing.
// PROPS_TURN_EASED has no case here: PhysicsVelocityPath sets its speed.
s32 ScriptOpSetFacing(ScriptCtx* ctx) {
    s8 op;
    s8 index;
    EntityData* data;
    s8 facing;
    s32 angle;
    s32 diff;

    angle = 0;
    op = ScriptReadS8();
    index = ScriptReadS8();
    data = ctx->entity->data;
    facing = op;
    switch (op) {
    case SCRIPT_FACE_TARGET:
        facing = data->target.side;
        break;

    case SCRIPT_FACE_AWAY:
        facing = -data->target.side;
        break;

    case SCRIPT_FACE_REVERSE:
        facing = -data->props.facing;
        break;

    case SCRIPT_FACE_ANGLE:
        angle = ctx->regs[index];
        break;
    }
    data->props.facing = facing;
    if (facing != SCRIPT_FACE_ANGLE) {
        if (facing == -1) {
            angle = -0x800;
        }
    }
    if (data->props.facingTarget == angle) {
        return 1;
    }
    data->props.facingTarget = angle;
    switch (data->props.flags & PROPS_TURN_MODE) {
    case PROPS_TURN_AT_ONCE:
        data->props.turnSpeed = 0;
        data->props.facingAngle = data->props.facingTarget;
        break;

    case PROPS_TURN_AT_RATE:
        diff = (data->props.facingAngle - data->props.facingTarget) & 0xFFF;
        if (diff == 0) {
            data->props.turnSpeed = 0;
        } else if (diff > 0x800) {
            data->props.turnSpeed = data->props.turnRate;
        } else {
            data->props.turnSpeed = -data->props.turnRate;
        }
        break;

    case PROPS_TURN_SCALED:
        diff = data->props.facingTarget - data->props.facingAngle;
        if (diff > 0x800) {
            diff -= 0x1000;
        } else if (diff < -0x800) {
            diff += 0x1000;
        }
        data->props.turnSpeed = (diff * data->props.turnRate) >> 12;
        break;
    }
    return 1;
}

s32 ScriptOpSetTurnRate(ScriptCtx* ctx) {
    s32 mode = ScriptReadS8();
    s32 value;
    EntityData* data;

    value = ScriptReadS16();
    data = ctx->entity->data;
    data->props.turnRate = value;
    //! @bug The turn mode (0 to 3) is neither masked nor read unsigned: a
    //! larger one sets other flags, a negative one every flag from bit 8 up.
    data->props.flags = (data->props.flags & ~PROPS_TURN_MODE) | mode;
    return 1;
}

s32 ScriptOpIfAnimFrame(ScriptCtx* ctx) {
    u8 op;
    s32 value;
    EntityData* data;
    s32 cur;
    s32 result;

    op = ScriptReadS8();
    value = ScriptReadS16();
    data = ctx->entity->data;
    cur = data->animTime >> 8;
    result = 0;
    switch (op) {
    case SCRIPT_CMP_EQ:
        if (cur == value) {
            result = 1;
        }
        break;

    case SCRIPT_CMP_NE:
        if (cur != value) {
            result = 1;
        }
        break;

    case SCRIPT_CMP_LT:
        if (cur < value) {
            result = 1;
        }
        break;

    case SCRIPT_CMP_LE:
        if (cur <= value) {
            result = 1;
        }
        break;

    case SCRIPT_CMP_GT:
        if (cur > value) {
            result = 1;
        }
        break;

    case SCRIPT_CMP_GE:
        if (cur >= value) {
            result = 1;
        }
        break;

    case SCRIPT_TEST_ANIM_ENDED:
        if (data->animFlags & ANIM_ENDED) {
            result = 1;
        }
        break;

    case SCRIPT_TEST_ANIM_RUNNING:
        if (!(data->animFlags & ANIM_ENDED)) {
            result = 1;
        }
        break;
    }
    if (!result) {
        ScriptSkipInstruction();
    }
    return 1;
}

s32 ScriptOpIfFacing(ScriptCtx* ctx) {
    u8 op;
    EntityData* data;
    EntityData* other;
    s8 result;

    SCRIPT_READ8(op);
    data = ctx->entity->data;
    result = 0;
    switch (op) {
    case SCRIPT_TEST_FACING_LEFT:
        if (data->props.facing == -1) {
            result = 1;
        }
        break;

    case SCRIPT_TEST_FACING_RIGHT:
        if (data->props.facing == 1) {
            result = 1;
        }
        break;

    case SCRIPT_TEST_FACING_TARGET:
        if (data->props.facing == data->target.side) {
            result = 1;
        }
        break;

    case SCRIPT_TEST_FACING_AWAY:
        if (data->props.facing != data->target.side) {
            result = 1;
        }
        break;

    case SCRIPT_TEST_TARGET_FACING_US:
        if (data->target.entity != NULL) {
            other = data->target.entity->data;
            if (other->generation == data->target.generation) {
                if ((other->props.facing == -1 && data->target.side == 1) ||
                    (other->props.facing == 1 && data->target.side == -1)) {
                    result = 1;
                }
            }
        }
        break;
    }
    if (!result) {
        ScriptSkipInstruction();
    }
    return 1;
}

s32 ScriptOpSetAnimFlags(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;

    data->animFlags = ScriptReadS8();
    return 1;
}

s32 ScriptOpSpawnChild(ScriptCtx* ctx) {
    s32 classId = ScriptReadS16();
    s32 variant = ScriptReadS16();

    g_SpawnedActor = ActorCreateAtParent(ctx->entity, classId, variant);
    return 1;
}

// Sets the EntityData.flags of `mode` in s_ScriptRemoveFlags: modes 0 and 1
// ask for the entity's removal, and with 1 and 2 its spawn point will not
// create it again. Every mode but SCRIPT_REMOVE_NO_RESPAWN_ONLY also ends the
// thread's run for this frame.
s32 ScriptOpRemove(ScriptCtx* ctx) {
    s8 mode;
    EntityData* data;

    SCRIPT_READ8(mode);
    data = ctx->entity->data;
    //! @bug `mode` is a signed byte used unchecked: past 3, or below 0, it
    //! reads beside s_ScriptRemoveFlags.
    data->flags.half[0] |= s_ScriptRemoveFlags[mode];
    return mode == SCRIPT_REMOVE_NO_RESPAWN_ONLY;
}

// Looks for a ledge (PathFindLedge) on the side the entity faces and keeps it
// in props.ledge.
s32 ScriptOpIfFacingLedge(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    PathLedge out;
    s8 found = 0;

    data->props.ledge.pathIndex = 0xFFFF;
    if (PathFindLedge(data, &out)) {
        if (out.side == -1) {
            if (data->props.facing == -1) {
                found = 1;
            }
        } else if (data->props.facing == 1) {
            found = 1;
        }
        if (found) {
            data->props.ledge = out;
        }
    }
    if (!found) {
        ScriptSkipInstruction();
    }
    return 1;
}

// Puts the entity at props.ledge, register `value` tenths of its height below
// it (SCRIPT_EDGE_FROM_HANG: 10 less; negative: its whole height) and stops it.
s32 ScriptOpPlaceOnLedge(ScriptCtx* ctx) {
    s32 mode;
    s32 value;
    EntityData* data;
    s32 delta;

    mode = ScriptReadU8();
    value = ScriptReadU8();
    value = ctx->regs[value];
    data = ctx->entity->data;
    if (data->pathState.paths == 0 || data->props.ledge.pathIndex == 0xFFFF) {
        return 1;
    }
    PathPlace(&data->pathState, data->props.ledge.pathIndex,
              data->props.ledge.point, data->props.ledge.step);
    if (mode == SCRIPT_EDGE_FROM_HANG) {
        value = 10 - value;
    }
    if (value < 0) {
        data->pathState.y = data->props.ledge.y + FIXED(data->pathState.height);
    } else {
        data->pathState.y =
            data->props.ledge.y + FIXED(data->pathState.height * value / 10);
    }
    delta = 0;
    if (data->props.ledge.side == -1) {
        if (value >= 0 && value <= 5) {
            delta = (-FIXED(data->props.width) * (5 - value)) / 5;
        }
    } else if (value >= 0 && value <= 5) {
        delta = (FIXED(data->props.width) * (5 - value)) / 5;
    }
    if (delta != 0) {
        PathMove(&data->pathState, delta, data->props.width);
    }
    data->props.velocity[0].speed = 0;
    data->props.velocity[1].speed = 0;
    data->props.velocity[2].speed = 0;
    data->props.velocity[0].targetSpeed = 0;
    data->props.velocity[1].targetSpeed = 0;
    data->props.velocity[2].targetSpeed = 0;
    data->props.velocity[0].speedAdd = 0;
    data->props.velocity[1].speedAdd = 0;
    data->props.velocity[2].speedAdd = 0;
    data->props.fallDistance = 0;
    return 1;
}

// Tests the buttons of pad `port & 1` against the mask: its defaultButtons with
// SCRIPT_PAD_DEFAULT_MAP, its buttons without; SCRIPT_PAD_NONE asks for none of
// them. Left and right together stand for the one behind the entity.
s32 ScriptOpIfPad(ScriptCtx* ctx) {
    s16 result = 0;
    s32 port = ScriptReadU8();
    s32 mask = ScriptReadS32();
    EntityData* data;

    if ((mask & (BUTTON_LEFT | BUTTON_RIGHT)) == (BUTTON_LEFT | BUTTON_RIGHT)) {
        data = ctx->entity->data;
        if (data->props.facing == -1) {
            mask &= ~BUTTON_LEFT;
        } else {
            mask &= ~BUTTON_RIGHT;
        }
    }
    if (port & SCRIPT_PAD_DEFAULT_MAP) {
        if (!(port & SCRIPT_PAD_NONE)) {
            if (g_Pads[port & 1].defaultButtons & mask) {
                result = 1;
            }
        } else {
            if (!(g_Pads[port & 1].defaultButtons & mask)) {
                result = 1;
            }
        }
    } else {
        if (!(port & SCRIPT_PAD_NONE)) {
            if (g_Pads[port & 1].buttons & mask) {
                result = 1;
            }
        } else {
            if (!(g_Pads[port & 1].buttons & mask)) {
                result = 1;
            }
        }
    }
    if (!result) {
        ScriptSkipInstruction();
    }
    return 1;
}

// Every test but SCRIPT_TEST_NO_TARGET needs a live target.
s32 ScriptOpIfTarget(ScriptCtx* ctx) {
    u8 op = ScriptReadU8();
    s32 value = ScriptReadS16();
    EntityData* data = ctx->entity->data;
    EntityData* other;
    s32 result = 0;

    if (data->target.entity != NULL &&
        (other = data->target.entity->data)->generation ==
            data->target.generation) {
        switch (op) {
        case SCRIPT_TEST_NO_TARGET:
            if (data->target.entity == NULL) {
                result = 1;
            }
            break;
        case SCRIPT_TEST_HAS_TARGET:
            if (data->target.entity != NULL) {
                result = 1;
            }
            break;
        case SCRIPT_TEST_TARGET_LEFT:
            if (data->target.side == -1) {
                result = 1;
            }
            break;
        case SCRIPT_TEST_TARGET_RIGHT:
            if (data->target.side == 1) {
                result = 1;
            }
            break;
        case SCRIPT_TEST_AHEAD:
            if (data->props.facing == data->target.side) {
                result = 1;
            }
            break;
        case SCRIPT_TEST_BEHIND:
            if (data->props.facing != data->target.side) {
                result = 1;
            }
            break;
        case SCRIPT_TEST_TARGET_ABOVE:
            if ((data->target.heightDiff >> 12) < value) {
                result = 1;
            }
            break;
        case SCRIPT_TEST_TARGET_BELOW:
            if ((data->target.heightDiff >> 12) > value) {
                result = 1;
            }
            break;
        case SCRIPT_TEST_TARGET_LIST:
            if (other->list == value) {
                result = 1;
            }
            break;
        case SCRIPT_TEST_TARGET_NOT_LIST:
            if (other->list != value) {
                result = 1;
            }
            break;
        case SCRIPT_TEST_TARGET_CLASS:
            if (other->classId == value) {
                result = 1;
            }
            break;
        case SCRIPT_TEST_TARGET_NOT_CLASS:
            if (other->classId != value) {
                result = 1;
            }
            break;
        case SCRIPT_TEST_TARGET_VARIANT:
            if (other->variant == value) {
                result = 1;
            }
            break;
        case SCRIPT_TEST_TARGET_NOT_VARIANT:
            if (other->variant != value) {
                result = 1;
            }
            break;
        }
    } else if (op == SCRIPT_TEST_NO_TARGET) {
        result = 1;
    }
    if (!result) {
        ScriptSkipInstruction();
    }
    return 1;
}

s32 ScriptOpWait(ScriptCtx* ctx) {
    u8 value = *g_ScriptPc;

    g_ScriptPc++;
    ctx->waitFrames = value;
    return 0;
}

// Waits a random number of frames, between the two bytes that follow.
s32 ScriptOpWaitRandom(ScriptCtx* ctx) {
    u8 min;
    u8 max;

    SCRIPT_READ8(min);
    SCRIPT_READ8(max);
    ctx->waitFrames = RngRange(min, max + 1);
    return 0;
}

s32 ScriptOpWaitUntil(ScriptCtx* ctx) {
    s32 kind = ScriptReadU8();
    EntityData* data = ctx->entity->data;

    switch (kind) {
    case SCRIPT_TEST_ANIM_ENDED:
        if (data->animFlags & ANIM_ENDED) {
            data->animFlags &= ~ANIM_ENDED;
            return 1;
        }
        break;
    case SCRIPT_TEST_TURN_DONE:
        if (data->props.turnSpeed == 0) {
            return 1;
        }
        break;
    default:
        ctx->waitFrames = 1;
        return 1;
    }
    // Not yet: wait a frame and run this instruction again.
    ctx->waitFrames = 1;
    g_ScriptPc -= 2;
    return 0;
}

s32 ScriptOpSetMoveSpeedY(ScriptCtx* ctx) {
    s32 value = ScriptReadS16();
    EntityData* data = ctx->entity->data;

    data->props.moveSpeedY = FIXED(value);
    return 1;
}

s32 ScriptOpSetTargetSpeedYImm(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    s32 product;

    product = data->props.moveSpeedY * ScriptReadS16();
    data->props.flags |= PROPS_DRIVE_Y;
    data->props.velocity[1].targetSpeed = product >> 8;
    return 1;
}

s32 ScriptOpSetSpeedYImm(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    s32 product;
    s32 value;

    product = data->props.moveSpeedY * ScriptReadS16();
    data->props.flags |= PROPS_DRIVE_Y;
    value = product >> 8;
    data->props.velocity[1].targetSpeed = value;
    data->props.velocity[1].speed = value;
    return 1;
}

s32 ScriptOpSetTargetSpeedYReg(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    s32 value;

    // Operand and result share value: dying twice, it gets the ROM's $v1.
    value = ctx->regs[ScriptReadU8()];
    value = data->props.moveSpeedY * value >> 8;
    data->props.flags |= PROPS_DRIVE_Y;
    data->props.velocity[1].targetSpeed = value;
    return 1;
}

s32 ScriptOpSetSpeedYReg(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    s32 value;

    // Operand and result share value: dying twice, it gets the ROM's $v1.
    value = ctx->regs[ScriptReadU8()];
    value = data->props.moveSpeedY * value >> 8;
    data->props.flags |= PROPS_DRIVE_Y;
    data->props.velocity[1].targetSpeed = value;
    data->props.velocity[1].speed = value;
    return 1;
}

s32 ScriptOpSetAccelY(ScriptCtx* ctx) {
    s32 value = ScriptReadS16();
    EntityData* data = ctx->entity->data;

    data->props.accelY = FIXED(value);
    return 1;
}

s32 ScriptOpSetDecelY(ScriptCtx* ctx) {
    s32 value = ScriptReadS16();
    EntityData* data = ctx->entity->data;

    data->props.decelY = FIXED(value);
    return 1;
}

s32 ScriptOpIfPathFlag(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    u8 expect = ScriptReadU8();
    s32 value = ScriptReadU8();
    s32 found = 0;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (value == data->pathState.pathFlags[i]) {
            found = 1;
            break;
        }
    }
    if (found != expect) {
        ScriptSkipInstruction();
    }
    return 1;
}

s32 ScriptOpIfTargetPathFlag(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    EntityData* other;
    u8 expect;
    s32 value;
    s32 found;
    s32 i;

    //! @bug Without a live target the skip comes before the two operands are
    //! read, so ScriptSkipInstruction takes the first one for the next opcode.
    if (data->target.entity != NULL) {
        other = data->target.entity->data;
        if (other->generation != data->target.generation) {
            ScriptSkipInstruction();
            return 1;
        }
    } else {
        ScriptSkipInstruction();
        return 1;
    }
    expect = ScriptReadU8();
    value = ScriptReadU8();
    found = 0;
    for (i = 0; i < 2; i++) {
        if (value == other->pathState.pathFlags[i]) {
            found = 1;
            break;
        }
    }
    if (found != expect) {
        ScriptSkipInstruction();
    }
    return 1;
}

// Runs the s_ScriptNatives command whose index follows in the stream.
s32 ScriptOpCallNative(ScriptCtx* ctx) {
    ScriptNativeDispatch(ctx, ScriptReadU16());
    return 1;
}

// Runs the s_RideRoutines command whose index follows in the stream.
s32 ScriptOpCallRide(ScriptCtx* ctx) {
    RideDispatch(ctx, ScriptReadU16());
    return 1;
}

// Takes the first of `count` entries whose chance is at least a roll in
// 0..0x7F and jumps to its offset (with SCRIPT_CALL in the count, calls it like
// ScriptOpGosub). With a count of 0, one chance byte follows: the next
// instruction is skipped when the roll is above it.
s32 ScriptOpRandomBranch(ScriptCtx* ctx) {
    u32 chance[16];
    u16 offset[16];
    u32 roll = RngNext() & 0x7F;
    u8 count = ScriptReadU8();
    u8 call;
    s32 i;

    //! @bug `count` goes up to 127 but the arrays hold 16: more entries write
    //! past them, over the saved $s0 and $ra.
    if (count == 0) {
        chance[0] = ScriptReadU8();
        if (chance[0] < roll) {
            ScriptSkipInstruction();
        }
        return 1;
    }
    call = count & SCRIPT_CALL;
    count &= 0x7F;
    for (i = 0; i < count; i++) {
        chance[i] = ScriptReadU8();
        offset[i] = ScriptReadU16();
    }
    for (i = 0; i < count; i++) {
        if (chance[i] >= roll) {
            if (!call) {
                g_ScriptPc = ctx->base + offset[i];
                break;
            }
            if (ctx->returnPc != NULL) {
                g_ScriptPc = NULL;
                return 0;
            }
            ctx->returnPc = g_ScriptPc;
            g_ScriptPc = ctx->base + offset[i];
            break;
        }
    }
    return 1;
}

static inline s32 IndexOrLast(s32 index, s32 count) {
    if (index < 0 || index >= count) {
        index = count - 1;
    }
    return index;
}

// Jump table: `count` offsets from `base` follow, and `regs[mode & 0x7F]`
// picks one (the last when out of range). With SCRIPT_CALL in `mode` it is a
// call, as ScriptOpGosub: `returnPc` keeps the address after the table.
s32 ScriptOpSwitch(ScriptCtx* ctx) {
    u8 count;
    s32 mode;
    s32 index;
    s32 offset;

    count = ScriptReadU8();
    mode = ScriptReadU8();
    //! @bug With a count of 0 the index is -1: the offset read back is the two
    //! operand bytes, and the thread goes to `base + (mode << 8)`.
    index = IndexOrLast(ctx->regs[mode & 0x7F], count);
    g_ScriptPc += index * 2;
    offset = ScriptReadU16();
    g_ScriptPc += (count - ++index) * 2;
    if (!(mode & SCRIPT_CALL)) {
        g_ScriptPc = ctx->base + offset;
    } else {
        if (ctx->returnPc != NULL) {
            g_ScriptPc = NULL;
            return 0;
        }
        ctx->returnPc = g_ScriptPc;
        g_ScriptPc = ctx->base + offset;
    }
    return 1;
}

s32 ScriptOpIfSprite(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    u8 which = ScriptReadU8();
    s16 result = 0;

    ent = ScriptSelectEntity(ent, which & 0x7F);
    if (ent != NULL) {
        result = ent->flagsKind.half[1] == ENTITY_KIND_SPRITE;
    }
    if (which & SCRIPT_NOT) {
        result = !result;
    }
    if (!result) {
        ScriptSkipInstruction();
    }
    return 1;
}

s32 ScriptOpIfEntityExists(ScriptCtx* ctx) {
    s32 which = ScriptReadU8();
    s16 found = ScriptSelectEntity(ctx->entity, which & 0x7F) != NULL;

    if (which & SCRIPT_NOT) {
        found ^= 1;
    }
    if (!found) {
        ScriptSkipInstruction();
    }
    return 1;
}

s32 ScriptOpSetEntity(ScriptCtx* ctx) {
    u8 which;
    u8 index;
    EntityData* data;

    SCRIPT_READ8(which);
    index = ScriptReadU8();
    data = ctx->entity->data;
    //! @bug No case checks for NULL: with no such entity the next handler
    //! reads through a NULL `entity`.
    switch (which) {
    case SCRIPT_ENTITY_SAVE:
        s_ScriptSavedEntity = ctx->entity;
        break;
    case SCRIPT_ENTITY_RESTORE:
        ctx->entity = s_ScriptSavedEntity;
        break;
    case SCRIPT_ENTITY_TARGET:
        ctx->entity = data->target.entity;
        break;
    case SCRIPT_ENTITY_SPAWNED:
        ctx->entity = g_SpawnedActor;
        break;
    case SCRIPT_ENTITY_HELD:
        ctx->entity = data->held;
        break;
    case SCRIPT_ENTITY_PARENT:
        ctx->entity = data->parent;
        break;
    case SCRIPT_ENTITY_CONTACT:
        ctx->entity = data->contact;
        break;
    case SCRIPT_ENTITY_PLAYER:
        ctx->entity = g_PlayerEntity;
        break;
    case SCRIPT_ENTITY_REG:
        ctx->entity = (Entity*)ctx->regs[index];
        break;
    }
    return 1;
}

s32 ScriptOpSetTarget(ScriptCtx* ctx) {
    Entity* ent;
    EntityData* data;
    EntityData* other;
    Entity* target;
    u8 mode;
    u8 index;

    ent = ctx->entity;
    //! @bug The return comes before the two operands are read: the thread
    //! then runs them as instructions.
    if (IS_BAD_PTR(ent) || IS_BAD_PTR(data = ent->data)) {
        g_ErrorCount += 1;
        return 1;
    }
    mode = ScriptReadS8();
    index = ScriptReadS8();
    switch (mode) {
    case SCRIPT_TARGET_SAVE:
        data->target.savedEntity = data->target.entity;
        data->target.savedGeneration = data->target.generation;
        break;
    case SCRIPT_TARGET_RESTORE:
        data->target.generation = data->target.savedGeneration;
        data->target.entity = target = data->target.savedEntity;
        if (target == NULL) {
            break;
        }
        //! @bug The saved target's data is read before IS_BAD_PTR checks the
        //! pointer.
        other = target->data;
        if (other->generation != data->target.generation) {
            data->target.entity = NULL;
            break;
        }
        if (IS_BAD_PTR(target)) {
            data->target.entity = NULL;
            data->target.generation = 0;
            g_ErrorCount += 1;
            break;
        }
        EntityTargetUpdateNow(data);
        return 1;
    case SCRIPT_TARGET_CONTACT:
        target = data->contact;
        if (target != NULL) {
            other = target->data;
            data->target.entity = target;
            data->target.generation = other->generation;
            EntityTargetUpdateNow(data);
            return 1;
        }
        data->target.entity = NULL;
        break;
    case SCRIPT_TARGET_SPAWNED:
        target = g_SpawnedActor;
        if (target != NULL) {
            other = target->data;
            data->target.entity = target;
            data->target.generation = other->generation;
            EntityTargetUpdateNow(data);
            return 1;
        }
        data->target.entity = NULL;
        break;
    case SCRIPT_TARGET_PARENT:
        target = data->parent;
        if (target != NULL) {
            other = target->data;
            data->target.entity = target;
            data->target.generation = other->generation;
            EntityTargetUpdateNow(data);
            return 1;
        }
        data->target.entity = NULL;
        break;
    case SCRIPT_TARGET_HELD:
        target = data->held;
        if (target != NULL) {
            other = target->data;
            data->target.entity = target;
            data->target.generation = other->generation;
            EntityTargetUpdateNow(data);
            return 1;
        }
        data->target.entity = NULL;
        break;
    case SCRIPT_TARGET_PLAYER:
        target = g_PlayerEntity;
        if (target != NULL) {
            other = target->data;
            data->target.entity = target;
            data->target.generation = other->generation;
            EntityTargetUpdateNow(data);
            return 1;
        }
        data->target.entity = NULL;
        break;
    case SCRIPT_TARGET_REG:
        target = (Entity*)ctx->regs[index];
        if (target != NULL) {
            other = target->data;
            if (other->generation == 0 ||
                (other->flags.half[0] & (ENTITY_DEAD | ENTITY_REMOVE))) {
                data->target.entity = NULL;
                break;
            }
            data->target.entity = target;
            data->target.generation = other->generation;
            EntityTargetUpdateNow(data);
            break;
        }
        data->target.entity = NULL;
        break;
    default:
        g_ErrorCount += 1;
        break;
    }
    return 1;
}

s32 ScriptOpIfFallDistance(ScriptCtx* ctx) {
    s32 result = 0;
    u8 mode = ScriptReadU8();
    s32 value = ScriptReadS16();
    EntityData* data = ctx->entity->data;
    EntityProps* props = &data->props;

    value <<= 12;
    switch (mode) {
    case SCRIPT_CMP_LT:
        if (props->fallDistance < value) {
            result = 1;
        }
        break;
    case SCRIPT_CMP_LE:
        if (props->fallDistance <= value) {
            result = 1;
        }
        break;
    case SCRIPT_CMP_GT:
        if (props->fallDistance > value) {
            result = 1;
        }
        break;
    case SCRIPT_CMP_GE:
        if (props->fallDistance >= value) {
            result = 1;
        }
        break;
    }
    if (!result) {
        ScriptSkipInstruction();
    }
    return 1;
}

s32 ScriptOpSetPropsFlags(ScriptCtx* ctx) {
    u32 mask = ScriptReadU32();
    u8 set;
    EntityData* data;

    SCRIPT_READ8(set);
    data = ctx->entity->data;
    if (set) {
        data->props.flags |= mask;
    } else {
        data->props.flags &= ~mask;
    }
    return 1;
}

s32 ScriptOpIfSurface(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    u8 expect;
    u8 value;

    SCRIPT_READ8(expect);
    SCRIPT_READ8(value);
    if ((value == data->pathState.surface) != expect) {
        ScriptSkipInstruction();
    }
    return 1;
}

// Restarts one of the entity's three threads at `offset` (0xFFFF stops it);
// if it is the calling thread, the stream goes on from there. A macro: as an
// inline function GCC merges the three copies, which the ROM keeps apart.
#define RESTART(script, offset)                                                \
    if ((offset) != 0xFFFF) {                                                  \
        (script).pc = (script).base + (offset);                                \
    } else {                                                                   \
        (script).pc = NULL;                                                    \
    }                                                                          \
    (script).waitFrames = 1;                                                   \
    (script).loopStart = NULL;                                                 \
    (script).returnPc = NULL;                                                  \
    if (ctx == &(script)) {                                                    \
        g_ScriptPc = ctx->pc;                                                  \
    }

s32 ScriptOpRestartThread(ScriptCtx* ctx) {
    u8 which;
    u16 offset;
    EntityData* data;

    SCRIPT_READ8(which);
    offset = ScriptReadU16();
    data = ctx->entity->data;
    switch (which) {
    case SCRIPT_THREAD_0:
        RESTART(data->thread0, offset);
        break;
    case SCRIPT_THREAD_1:
        RESTART(data->thread1, offset);
        break;
    case SCRIPT_THREAD_MAIN:
        RESTART(data->mainThread, offset);
        break;
    }
    return 1;
}

s32 ScriptOpState(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    EntityData* other;
    u8 op;
    u8 value;
    u8 result;

    if (data->target.entity != NULL) {
        other = data->target.entity->data;
        if (other->generation != data->target.generation) {
            other = NULL;
        }
    } else {
        other = NULL;
    }
    SCRIPT_READ8(op);
    value = ScriptReadU8();
    result = 0;
    switch (op) {
    case SCRIPT_STATE_SET:
        data->props.state = value;
        result = 1;
        break;

    case SCRIPT_STATE_IS:
        if (data->props.state == value) {
            result = 1;
        }
        break;

    case SCRIPT_STATE_IS_NOT:
        if (data->props.state != value) {
            result = 1;
        }
        break;

    case SCRIPT_STATE_TARGET_IS:
        if (other != NULL && other->props.state == value) {
            result = 1;
        }
        break;

    case SCRIPT_STATE_TARGET_IS_NOT:
        if (other != NULL && other->props.state != value) {
            result = 1;
        }
        break;
    }
    if (!result) {
        ScriptSkipInstruction();
    }
    return 1;
}

s32 ScriptOpSetVisible(ScriptCtx* ctx) {
    u16 flags;
    u8 visible;
    EntityData* data;

    visible = *g_ScriptPc;
    g_ScriptPc += 1;
    data = ctx->entity->data;
    if (visible & 0xFF) {
        flags = data->flags.half[0] & ~ENTITY_HIDDEN;
    } else {
        flags = data->flags.half[0] | ENTITY_HIDDEN;
    }
    data->flags.half[0] = flags;
    return 1;
}

void EntityVarSet(u8* data, u8 field, s32 value) {
    u8* var;

    if (field > 0x80) {
        return;
    }
    var = data + s_EntityVars[field].offset;
    switch (s_EntityVars[field].size) {
    case 1:
        *var = value;
        break;
    case 2:
        *(s16*)var = value;
        break;
    case 4:
        *(s32*)var = value;
        break;
    }
}

s32 EntityVarGet(u8* data, u8 field) {
    u8* var;

    if (field > 0x80) {
        return 0;
    }
    var = data + s_EntityVars[field].offset;
    switch (s_EntityVars[field].size) {
    case 1:
        return *(s8*)var;
    case 2:
        return *(s16*)var;
    case 4:
        return *(s32*)var;
    }
    g_ErrorCount++;
    return 0;
}

void EntityVarAdd(u8* data, u8 field, s32 value) {
    u8* var;

    if (field > 0x80) {
        return;
    }
    var = data + s_EntityVars[field].offset;
    switch (s_EntityVars[field].size) {
    case 1:
        *var += value;
        break;
    case 2:
        *(s16*)var += value;
        break;
    case 4:
        *(s32*)var += value;
        break;
    }
}

void EntityVarBitOp(u8* data, u8 field, u8 op, s32 value) {
    u8* var;
    u8 size;
    s32 current;

    if (field > 0x80) {
        return;
    }
    var = data + s_EntityVars[field].offset;
    size = s_EntityVars[field].size;
    switch (size) {
    case 1:
        current = *(s8*)var;
        break;
    case 2:
        current = *(s16*)var;
        break;
    case 4:
        current = *(s32*)var;
        break;
    default:
        g_ErrorCount++;
        return;
    }
    switch (op) {
    case SCRIPT_BIT_OR:
        current |= value;
        break;
    case SCRIPT_BIT_AND:
        current &= value;
        break;
    }
    switch (size) {
    case 1:
        *var = current;
        break;
    case 2:
        *(s16*)var = current;
        break;
    case 4:
        *(s32*)var = current;
        break;
    }
}

s32 ScriptOpEntityVarGet(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    s32 which = ScriptReadU8();
    u8 field = ScriptReadU8();
    u8 dst = ScriptReadU8();

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        ctx->regs[dst] = EntityVarGet(ent->data, field);
    }
    return 1;
}

s32 ScriptOpEntityVarSetImm(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    s32 which = ScriptReadU8();
    u8 field = ScriptReadU8();
    s32 value = ScriptReadS32();

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        EntityVarSet(ent->data, field, value);
    }
    return 1;
}

s32 ScriptOpEntityVarSetReg(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    s32 which = ScriptReadU8();
    u8 field = ScriptReadU8();
    s32 value = ctx->regs[ScriptReadU8()];

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        EntityVarSet(ent->data, field, value);
    }
    return 1;
}

s32 ScriptOpEntityVarAddImm(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    s32 which = ScriptReadU8();
    u8 field = ScriptReadU8();
    s32 value = ScriptReadS32();

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        EntityVarAdd(ent->data, field, value);
    }
    return 1;
}

s32 ScriptOpEntityVarAddReg(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    s32 which = ScriptReadU8();
    u8 field = ScriptReadU8();
    s32 value = ctx->regs[ScriptReadU8()];

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        EntityVarAdd(ent->data, field, value);
    }
    return 1;
}

s32 ScriptOpEntityVarBitOpImm(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    s32 which = ScriptReadU8();
    u8 op = ScriptReadU8();
    u8 field = ScriptReadU8();
    s32 value = ScriptReadS32();

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        EntityVarBitOp(ent->data, field, op, value);
    }
    return 1;
}

s32 ScriptOpEntityVarBitOpReg(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    s32 which = ScriptReadU8();
    u8 op = ScriptReadU8();
    u8 field = ScriptReadU8();
    s32 value = ctx->regs[ScriptReadU8()];

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        EntityVarBitOp(ent->data, field, op, value);
    }
    return 1;
}

s32 ScriptOpIfEntityVar(ScriptCtx* ctx) {
    s32 result = 0;
    Entity* ent = ctx->entity;
    s32 which = ScriptReadU8();
    u8 field = ScriptReadU8();
    u8 op = ScriptReadU8();
    s32 value = ScriptReadS32();
    s32 var;

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        var = EntityVarGet(ent->data, field);
        switch (op) {
        case SCRIPT_CMP_EQ:
            if (var == value) {
                result = 1;
            }
            break;
        case SCRIPT_CMP_NE:
            if (var != value) {
                result = 1;
            }
            break;
        case SCRIPT_CMP_LT:
            if (var < value) {
                result = 1;
            }
            break;
        case SCRIPT_CMP_LE:
            if (var <= value) {
                result = 1;
            }
            break;
        case SCRIPT_CMP_GT:
            if (var > value) {
                result = 1;
            }
            break;
        case SCRIPT_CMP_GE:
            if (var >= value) {
                result = 1;
            }
            break;
        }
    }
    if (!result) {
        ScriptSkipInstruction();
    }
    return 1;
}

s32 ScriptOpIfEntityVarMask(ScriptCtx* ctx) {
    s32 result = 0;
    Entity* ent = ctx->entity;
    s32 which = ScriptReadU8();
    u8 field = ScriptReadU8();
    u8 mode = ScriptReadU8();
    s32 mask = ScriptReadS32();
    s32 bits;

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        bits = EntityVarGet(ent->data, field) & mask;
        switch (mode) {
        case SCRIPT_MASK_ANY:
            if (bits != 0) {
                result = 1;
            }
            break;
        case SCRIPT_MASK_NONE:
            if (bits == 0) {
                result = 1;
            }
            break;
        case SCRIPT_MASK_ALL:
            if (bits == mask) {
                result = 1;
            }
            break;
        case SCRIPT_MASK_NOT_ALL:
            if (bits != mask) {
                result = 1;
            }
            break;
        }
    }
    if (!result) {
        ScriptSkipInstruction();
    }
    return 1;
}

s32 ScriptOpIfRegMask(ScriptCtx* ctx) {
    s32 result = 0;
    u8 index = ScriptReadU8();
    u8 mode = ScriptReadU8();
    s32 mask = ScriptReadS32();
    s32 value = ctx->regs[index];

    mask &= value;
    switch (mode) {
    case SCRIPT_MASK_ANY:
        if (mask != 0) {
            result = 1;
        }
        break;
    case SCRIPT_MASK_NONE:
        if (mask == 0) {
            result = 1;
        }
        break;
    case SCRIPT_MASK_ALL:
        if (mask == value) {
            result = 1;
        }
        break;
    case SCRIPT_MASK_NOT_ALL:
        if (mask != value) {
            result = 1;
        }
        break;
    }
    if (!result) {
        ScriptSkipInstruction();
    }
    return 1;
}

s32 ScriptOpSetSpriteMode(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    Particle* node;

    switch (ScriptReadU8()) {
    case SCRIPT_DRAW_MODEL:
        ent->flagsKind.half[1] = ENTITY_KIND_MODEL;
        if (ent->sprite != NULL) {
            ParticleFree(ent->sprite);
            ent->sprite = NULL;
        }
        break;
    case SCRIPT_DRAW_SPRITE:
        if (ent->sprite != NULL) {
            ent->flagsKind.half[1] = ENTITY_KIND_SPRITE;
        } else {
            node = ParticleCreate(PARTICLE_PRIORITY_HIGH);
            if (node != NULL) {
                node->flags |= PARTICLE_NO_LIFE;
                ent->flagsKind.half[1] = ENTITY_KIND_SPRITE;
                ent->sprite = node;
            }
        }
        break;
    }
    return 1;
}

s32 ScriptOpSetSpriteParam(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    Particle* node = ent->sprite;
    u8 mode = ScriptReadU8();
    s32 value = ScriptReadS32();
    SpriteSheet* sheet;

    // The ROM tests the node twice: once as read before the stream bytes,
    // once re-read after them (the stores make CSE keep both).
    if (node != NULL && ent->sprite != NULL) {
        if (mode & SCRIPT_REG) {
            value = ctx->regs[value];
        }
        switch (mode & 0x7F) {
        case 0:
            ent->sprite->sprite->flags = value;
            break;
        case 1:
            ent->sprite->rotX = value;
            break;
        case 2:
            ent->sprite->rotY = value;
            break;
        case 3:
            ent->sprite->rotZ = value;
            break;
        case 4:
            ent->sprite->sprite->scale = value;
            break;
        case 5:
            ent->sprite->sprite->scaleY = value;
            break;
        case 6:
            ent->sprite->color.c.r = value;
            break;
        case 7:
            ent->sprite->color.c.g = value;
            break;
        case 8:
            ent->sprite->color.c.b = value;
            break;
        case 9:
            ent->sprite->sprite->frameStep = value;
            break;
        case 10:
            ent->sprite->x = FIXED(value);
            break;
        case 11:
            ent->sprite->y = FIXED(value);
            break;
        case 12:
            ent->sprite->z = FIXED(value);
            break;
        case 13:
            sheet = ent->sprite->sprite->sheet;
            if (sheet != NULL && value >= sheet->frameCount) {
                value = sheet->frameCount - 1;
            }
            ent->sprite->sprite->frame = value;
            ent->sprite->sprite->framePos = value << 8;
            break;
        }
    }
    return 1;
}

s32 ScriptOpAddCollisionBoxImm(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    KxpsBox box;
    VECTOR offset;
    EntityData* data;

    SCRIPT_READ8(box.type);
    SCRIPT_READ8(box.id);
    offset.vx = ScriptReadS16();
    offset.vy = ScriptReadS16();
    offset.vz = ScriptReadS16();
    box.halfZ = box.halfX = ScriptReadS16();
    box.halfY = ScriptReadS16();
    data = ent->data;
    if (data->flags.half[0] & ENTITY_NEW) {
        return 1;
    }
    box.centerX.half =
        (ent->matrix.m[0][0] * offset.vx + ent->matrix.m[0][1] * offset.vy +
         ent->matrix.m[0][2] * offset.vz) >>
        12;
    box.centerY.half =
        (ent->matrix.m[1][0] * offset.vx + ent->matrix.m[1][1] * offset.vy +
         ent->matrix.m[1][2] * offset.vz) >>
        12;
    box.centerZ.half =
        (ent->matrix.m[2][0] * offset.vx + ent->matrix.m[2][1] * offset.vy +
         ent->matrix.m[2][2] * offset.vz) >>
        12;
    CollisionBoxAdd(ent->data, ent->matrix.t, &box);
    return 1;
}

s32 ScriptOpSetList(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    s32 list = ScriptReadU8();
    EntityData* data = ent->data;

    EntityListUnlink(ent);
    //! @bug The byte operand is not checked against ENTITY_LIST_COUNT: from 15
    //! up the links land past g_EntityLists and g_EntityListTails
    //! (g_EntityListTails[15] is libcd's StRingSize, StSetRing), and no loop
    //! walks the entity.
    data->list = list;
    EntityListPrepend(ent);
    return 1;
}

// `value` is in frames (SCRIPT_REG in `mode`: a register).
s32 ScriptOpSetAnimTime(ScriptCtx* ctx) {
    s32 mode = ScriptReadU8();
    s32 value = ScriptReadS8();
    EntityData* data;

    if (mode & SCRIPT_REG) {
        value = ctx->regs[value];
    }
    data = ctx->entity->data;
    switch (mode & 0x7F) {
    case SCRIPT_ANIM_TIME_SET:
        data->animTime = value << 8;
        break;
    case SCRIPT_ANIM_TIME_END:
        data->animTime = 0x7FFFFF00;
        break;
    case SCRIPT_ANIM_TIME_ADD:
        data->animTime += value << 8;
        break;
    }
    return 1;
}

// `index` is the word's, or with AT_REG that of the register that has it;
// `value` is the number to store (STORE_IMM) or the register to load or store.
s32 ScriptOpGlobalVar(ScriptCtx* ctx) {
    u8 op = ScriptReadU8();
    u32 index = ScriptReadU16();
    s32 value = ScriptReadS32();
    s32* var;

    //! @bug The register bound is 16 where the last register is 14, here and
    //! in ScriptOpIfGlobal and ScriptOpIfGlobalMask: indexes 15 and 16 read
    //! `entity` and `pc`, whose addresses fail the next test. That test is one
    //! too high: it lets word 0x15E through (ScriptGlobals). A register in
    //! `value` is not checked at all, and class CRYSTAL's script relies on it:
    //! it stores register 15, its `entity`, in vars.spawnCenter.
    if (op >= SCRIPT_GLOBAL_LOAD_AT_REG) {
        if (index > 0x10) {
            return 1;
        }
        index = ctx->regs[index];
    }
    if (index >= 0x15F) {
        return 1;
    }
    var = &g_ScriptGlobals.words[index];
    switch (op) {
    case SCRIPT_GLOBAL_LOAD:
    case SCRIPT_GLOBAL_LOAD_AT_REG:
        ctx->regs[value] = *var;
        break;
    case SCRIPT_GLOBAL_STORE_IMM:
    case SCRIPT_GLOBAL_STORE_IMM_AT_REG:
        *var = value;
        break;
    case SCRIPT_GLOBAL_STORE_REG:
    case SCRIPT_GLOBAL_STORE_REG_AT_REG:
        *var = ctx->regs[value];
        break;
    }
    return 1;
}

s32 ScriptCompare(s32 value, u8 op, s32 operand) {
    s32 result = 0;

    switch (op) {
    case SCRIPT_CMP_EQ:
        if (value == operand) {
            result = 1;
        }
        break;
    case SCRIPT_CMP_NE:
        if (value != operand) {
            result = 1;
        }
        break;
    case SCRIPT_CMP_LT:
        if (value < operand) {
            result = 1;
        }
        break;
    case SCRIPT_CMP_LE:
        if (value <= operand) {
            result = 1;
        }
        break;
    case SCRIPT_CMP_GT:
        if (value > operand) {
            result = 1;
        }
        break;
    case SCRIPT_CMP_GE:
        if (value >= operand) {
            result = 1;
        }
        break;
    }
    return result;
}

s32 ScriptOpIfGlobal(ScriptCtx* ctx) {
    u8 indirect = ScriptReadU8();
    u32 index = ScriptReadU16();
    u8 op = ScriptReadU8();
    s32 value = ScriptReadS32();

    //! @bug The register bound lets 15 and 16 through, as in
    //! ScriptOpGlobalVar.
    if (indirect) {
        if (index > 0x10) {
            return 1;
        }
        index = ctx->regs[index];
    }
    if (index < 0x15F) {
        if (!ScriptCompare(g_ScriptGlobals.words[index], op, value)) {
            ScriptSkipInstruction();
        }
    }
    return 1;
}

s32 ScriptOpIfGlobalMask(ScriptCtx* ctx) {
    u32 index = ScriptReadU16();
    u8 mode = ScriptReadU8();
    s32 mask = ScriptReadS32();
    s32 result;

    if (index & SCRIPT_INDEX_REG) {
        index &= 0x7FFF;
        //! @bug The register bound lets 15 and 16 through, as in
        //! ScriptOpGlobalVar.
        if (index > 0x10) {
            return 1;
        }
        index = ctx->regs[index];
    }
    if (index >= 0x15F) {
        return 1;
    }
    // The word reuses `index`: in a local of its own it takes other registers.
    index = g_ScriptGlobals.words[index];
    result = 0;
    index &= mask;
    switch (mode) {
    case SCRIPT_MASK_ANY:
        if (index != 0) {
            result = 1;
        }
        break;
    case SCRIPT_MASK_NONE:
        if (index == 0) {
            result = 1;
        }
        break;
    case SCRIPT_MASK_ALL:
        if (index == mask) {
            result = 1;
        }
        break;
    case SCRIPT_MASK_NOT_ALL:
        if (index != mask) {
            result = 1;
        }
        break;
    }
    if (!result) {
        ScriptSkipInstruction();
    }
    return 1;
}

s32 ScriptOpIfPoint(ScriptCtx* ctx) {
    s32 i;
    s32 found = 0;
    EntityData* data = ctx->entity->data;
    EntityPoint* spot = data->points;
    u8 mode = ScriptReadU8();
    u16 id = ScriptReadU16();

    //! @bug The id operand is 16 bits but EntityPoint.id a byte: an id above
    //! 0xFF never matches.
    for (i = 0; i < data->boxCounts[BOX_POINTS]; i++, spot++) {
        if (spot->id == id) {
            found = 1;
            break;
        }
    }
    if (mode == SCRIPT_CMP_EQ && found == 1) {
        found = 1;
    } else if (mode == SCRIPT_CMP_NE && found == 0) {
        found = 1;
    } else {
        found = 0;
    }
    if (!found) {
        ScriptSkipInstruction();
    }
    return 1;
}

// Aims the entity (`part` negative: through its rot targets) or its part
// `part` (through the part's matrix, locking it against the animation) at the
// selected entity.
s32 ScriptOpAimAtEntity(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    s8 part = ScriptReadU8();
    s32 which = ScriptReadU8();
    u8 mode = ScriptReadU8();
    EntityData* data = ent->data;
    Entity* target;
    Entity* child;
    MATRIX* mtx;
    VECTOR pos;
    VECTOR delta;
    s32 i;
    s32 dist;
    s32 pitch;
    s32 yaw;
    s32 pathSinCos;
    s32 row0;
    s32 back;
    s32 pivotY;
    s32 dx;
    s32 pitchSinCos;
    s32 pitchSin;
    // One pitchCos for both pitch blocks: set twice, its extension is not a
    // birthing insn for sched1, which then computes the cosine before the sine.
    s32 pitchCos;
    s32 pathPitchSinCos;
    s32 pathPitchSin;
    s32 yawSinCos;
    s32 yawSin;
    s32 yawCos;

    target = ScriptSelectEntity(ent, which);
    if (target != NULL) {
        if (part >= 0) {
            child = ent->parts;
            i = part;
            while (i--) {
                if (child == NULL) {
                    break;
                }
                child = child->next;
            }
            if (child == NULL) {
                g_ErrorCount++;
                return 1;
            }
            mtx = &child->matrix;
            data->lockedParts |= 1 << part;
            pos.vx = ent->matrix.t[0] + FIXED(mtx->t[0]);
            pos.vy = ent->matrix.t[1] + FIXED(mtx->t[1]);
            pos.vz = ent->matrix.t[2] + FIXED(mtx->t[2]);
        } else {
            pos.vx = ent->matrix.t[0];
            pos.vy = ent->matrix.t[1];
            pos.vz = ent->matrix.t[2];
            mtx = &ent->matrix;
        }
        switch (mode) {
        case SCRIPT_AIM_YAW_PITCH:
            delta.vx = target->matrix.t[0] - pos.vx;
            delta.vy = target->matrix.t[1] - pos.vy;
            delta.vz = target->matrix.t[2] - pos.vz;
            dist = ApproxDist2d(delta.vx, delta.vz);
            pitch = Atan2(delta.vy >> 12, dist >> 12);
            yaw = Atan2(delta.vx >> 12, delta.vz >> 12);
            if (part >= 0) {
                pitch -= data->props.rot[0].angle;
                back = yaw + 0x800;
                yaw = back - data->props.rot[1].angle;
                pitchSinCos = g_SinCosTable[pitch & 0xFFF];
                pitchSin = pitchSinCos >> 16;
                pitchCos = (s16)pitchSinCos;
                mtx->m[0][0] = 0x1000;
                mtx->m[1][0] = 0;
                mtx->m[2][0] = 0;
                mtx->m[0][1] = 0;
                mtx->m[0][2] = 0;
                mtx->m[2][1] = pitchSin;
                mtx->m[1][1] = pitchCos;
                mtx->m[2][2] = pitchCos;
                mtx->m[1][2] = -pitchSin;
                if (yaw & 0xFFF) {
                    yawSinCos = g_SinCosTable[yaw & 0xFFF];
                    yawSin = yawSinCos >> 16;
                    yawCos = (s16)yawSinCos;
                    row0 = mtx->m[0][0];
                    mtx->m[0][0] =
                        (row0 * yawCos + mtx->m[2][0] * yawSin) >> 12;
                    mtx->m[2][0] =
                        (mtx->m[2][0] * yawCos - row0 * yawSin) >> 12;
                    row0 = mtx->m[0][1];
                    mtx->m[0][1] =
                        (row0 * yawCos + mtx->m[2][1] * yawSin) >> 12;
                    mtx->m[2][1] =
                        (mtx->m[2][1] * yawCos - row0 * yawSin) >> 12;
                    row0 = mtx->m[0][2];
                    mtx->m[0][2] =
                        (row0 * yawCos + mtx->m[2][2] * yawSin) >> 12;
                    mtx->m[2][2] =
                        (mtx->m[2][2] * yawCos - row0 * yawSin) >> 12;
                }
            } else {
                data->props.rot[1].target = yaw - 0x400;
                data->props.flags &= ~(PROPS_PATH_YAW | PROPS_SLOPE_PITCH);
                data->props.facingAngle = 0;
                data->props.facingTarget = 0;
                data->props.rot[0].target = pitch;
                data->props.rot[0].flags &= ~ROT_SPIN;
                data->props.rot[1].flags &= ~ROT_SPIN;
            }
            break;
        case SCRIPT_AIM_PATH_PITCH:
            delta.vx = ApproxDist2d(
                target->matrix.t[0] - pos.vx, target->matrix.t[2] - pos.vz);
            dx = target->matrix.t[0] - pos.vx;
            pathSinCos = g_SinCosTable[data->pathState.angle & 0xFFF];
            if ((dx >> 12) * -(pathSinCos >> 16) +
                    ((target->matrix.t[2] - pos.vz) >> 12) * -(s16)pathSinCos <
                0) {
                delta.vx = -delta.vx;
            }
            pivotY = pos.vy + 0x380000;
            delta.vy = target->matrix.t[1] - pivotY;
            pitch = Atan2(delta.vx >> 12, delta.vy >> 12);
            if (part >= 0) {
                pitch -= data->props.rot[0].angle;
                pathPitchSinCos = g_SinCosTable[pitch & 0xFFF];
                pathPitchSin = pathPitchSinCos >> 16;
                pitchCos = (s16)pathPitchSinCos;
                mtx->m[0][0] = 0x1000;
                mtx->m[1][0] = 0;
                mtx->m[2][0] = 0;
                mtx->m[0][1] = 0;
                mtx->m[0][2] = 0;
                mtx->m[2][1] = pathPitchSin;
                mtx->m[1][1] = pitchCos;
                mtx->m[1][2] = -pathPitchSin;
                mtx->m[2][2] = pitchCos;
            } else {
                data->props.rot[0].target = 0xC00 - pitch;
                data->props.rot[0].flags &= ~ROT_SPIN;
            }
            break;
        }
    }
    return 1;
}

s32 ScriptOpRegSetReg(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->regs[dst] = ctx->regs[src];
    return 1;
}

s32 ScriptOpRegSetImm(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->regs[index] = ScriptReadU32();
    return 1;
}

s32 ScriptOpRegAddReg(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->regs[dst] += ctx->regs[src];
    return 1;
}

s32 ScriptOpRegAddImm(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->regs[index] += ScriptReadU32();
    return 1;
}

s32 ScriptOpRegSubReg(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->regs[dst] -= ctx->regs[src];
    return 1;
}

s32 ScriptOpRegSubImm(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->regs[index] -= ScriptReadU32();
    return 1;
}

s32 ScriptOpRegAndReg(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->regs[dst] &= ctx->regs[src];
    return 1;
}

s32 ScriptOpRegAndImm(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->regs[index] &= ScriptReadU32();
    return 1;
}

s32 ScriptOpRegOrReg(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->regs[dst] |= ctx->regs[src];
    return 1;
}

s32 ScriptOpRegOrImm(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->regs[index] |= ScriptReadU32();
    return 1;
}

s32 ScriptOpRegXorReg(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->regs[dst] ^= ctx->regs[src];
    return 1;
}

s32 ScriptOpRegXorImm(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->regs[index] ^= ScriptReadU32();
    return 1;
}

s32 ScriptOpRegNeg(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->regs[index] = -ctx->regs[index];
    return 1;
}

s32 ScriptOpRegNot(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->regs[index] = ~ctx->regs[index];
    return 1;
}

s32 ScriptOpRegRandomReg(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->regs[dst] = RngBelow(ctx->regs[src] + 1);
    return 1;
}

s32 ScriptOpRegRandomImm(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->regs[index] = RngBelow(ScriptReadS32() + 1);
    return 1;
}

s32 ScriptOpRegMulReg(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->regs[dst] *= ctx->regs[src];
    return 1;
}

s32 ScriptOpRegMulImm(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->regs[index] *= ScriptReadU32();
    return 1;
}

s32 ScriptOpRegDivReg(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->regs[dst] /= ctx->regs[src];
    return 1;
}

s32 ScriptOpRegDivImm(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->regs[index] /= ScriptReadS32();
    return 1;
}

s32 ScriptOpRegModReg(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->regs[dst] %= ctx->regs[src];
    return 1;
}

s32 ScriptOpRegModImm(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->regs[index] %= ScriptReadS32();
    return 1;
}

s32 ScriptOpRegShlReg(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->regs[dst] <<= ctx->regs[src];
    return 1;
}

s32 ScriptOpRegShlImm(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->regs[index] <<= ScriptReadU32();
    return 1;
}

s32 ScriptOpRegShrReg(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->regs[dst] >>= ctx->regs[src];
    return 1;
}

s32 ScriptOpRegShrImm(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->regs[index] >>= ScriptReadU32();
    return 1;
}

s32 ScriptOpRegSin(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->regs[dst] = g_SinCosTable[ctx->regs[src] & 0xFFF] >> 16;
    return 1;
}

s32 ScriptOpRegAtan2(ScriptCtx* ctx) {
    u8 dst;
    s32 y;
    s32 x;

    SCRIPT_READ8(dst);
    y = ctx->regs[ScriptReadU8()];
    x = ctx->regs[ScriptReadU8()];
    ctx->regs[dst] = Atan2(y, x);
    return 1;
}

s32 ScriptOpIfRegReg(ScriptCtx* ctx) {
    u8 left;
    u8 op;
    u8 right;

    SCRIPT_READ8(left);
    SCRIPT_READ8(op);
    SCRIPT_READ8(right);
    if (ScriptCompare(ctx->regs[left], op, ctx->regs[right]) == 0) {
        ScriptSkipInstruction();
    }
    return 1;
}

s32 ScriptOpIfRegImm(ScriptCtx* ctx) {
    u8 index;
    u8 op;

    SCRIPT_READ8(index);
    SCRIPT_READ8(op);
    if (ScriptCompare(ctx->regs[index], op, ScriptReadS32()) == 0) {
        ScriptSkipInstruction();
    }
    return 1;
}

s32 ScriptOpRegLoadScriptByte(ScriptCtx* ctx) {
    s32 src = ScriptReadU8();
    s32 dst = ScriptReadU8();

    ctx->regs[dst] = ctx->base[ctx->regs[src]];
    return 1;
}

// SCRIPT_END_THREAD is for good (a NULL pc), not just for the frame.
s32 ScriptOpStartOrEndThread(ScriptCtx* ctx) {
    u8 mode;
    u16 offset;
    EntityData* data;
    ScriptCtx* thread;
    u8 result;

    SCRIPT_READ8(mode);
    offset = ScriptReadU16();
    data = ctx->entity->data;
    result = 1;
    switch (mode) {
    case SCRIPT_START_THREAD:
        thread = EntityAddScriptThread(data);
        if (thread != NULL) {
            //! @bug ScriptThreadCopy copies the entity, the stream and the
            //! record, not the registers: the new thread starts with whatever
            //! was in the block HeapAlloc gave it.
            ScriptThreadCopy(ctx, thread);
            thread->pc = ctx->base + offset;
        }
        break;
    case SCRIPT_END_THREAD:
        g_ScriptPc = NULL;
        result = 0;
        break;
    }
    return result;
}

s32 ScriptOpEditSpawnPoint(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    u8 mode;
    u16 value;
    EntityData* data;
    SpawnPoint* node;

    SCRIPT_READ8(mode);
    value = ScriptReadS16();
    data = ent->data;
    if (mode == SCRIPT_SPAWN_CREATE) {
        if (data->spawnPoint != NULL) {
            return 1;
        }
        EntityAddSpawnPoint(ent);
        mode = SCRIPT_SPAWN_PLACE;
    }
    node = data->spawnPoint;
    if (node != NULL) {
        switch (mode) {
        case SCRIPT_SPAWN_PLACE:
            node->pathIndex = data->pathState.pathIndex;
            node->point = data->pathState.point;
            node->step = data->pathState.step;
            node->x =
                (ent->matrix.t[0] - data->props.velocity[0].oscApplied) >> 12;
            node->y =
                (ent->matrix.t[1] - data->props.velocity[1].oscApplied) >> 12;
            node->z =
                (ent->matrix.t[2] - data->props.velocity[2].oscApplied) >> 12;
            break;
        case SCRIPT_SPAWN_VARIANT:
            node->variant = value;
            break;
        case SCRIPT_SPAWN_CLASS:
            node->classId = value;
            break;
        case SCRIPT_SPAWN_VIEW_MARGIN_X:
            data->viewMarginX = value;
            node->viewMarginX = value;
            break;
        case SCRIPT_SPAWN_VIEW_TOP:
            data->viewTop = value;
            node->viewTop = value;
            break;
        case SCRIPT_SPAWN_VIEW_BOTTOM:
            data->viewBottom = value;
            node->viewBottom = value;
            break;
        case SCRIPT_SPAWN_VIEW_DEPTH:
            data->viewDepth = value;
            node->viewDepth = value;
            break;
        case SCRIPT_SPAWN_ROT_X:
            node->rotX = ctx->regs[value];
            break;
        case SCRIPT_SPAWN_ROT_Y:
            node->rotY = ctx->regs[value];
            break;
        case SCRIPT_SPAWN_INITIALIZED:
            node->flags |= SPAWN_INITIALIZED;
            break;
        case SCRIPT_SPAWN_OFF_PATH:
            node->flags &= ~SPAWN_ON_PATH;
            break;
        case SCRIPT_SPAWN_ON_PATH:
            node->flags |= SPAWN_ON_PATH;
            break;
        case SCRIPT_SPAWN_NO_RESTORE:
            node->flags |= SPAWN_NO_RESTORE;
            break;
        case SCRIPT_SPAWN_ALWAYS:
            node->flags |= SPAWN_ALWAYS;
            break;
        }
    }
    return 1;
}

s32 ScriptOpSetPositionImm(ScriptCtx* ctx) {
    u8 axis;
    s32 value;
    Entity* ent;
    EntityData* data;

    SCRIPT_READ8(axis);
    value = FIXED(ScriptReadU32());
    ent = ctx->entity;
    data = ent->data;
    switch (axis) {
    case AXIS_X:
        ent->matrix.t[0] = value;
        data->pathState.x = value;
        break;
    case AXIS_Y:
        ent->matrix.t[1] = value;
        data->pathState.y = value;
        break;
    case AXIS_Z:
        ent->matrix.t[2] = value;
        data->pathState.z = value;
        break;
    }
    return 1;
}

s32 ScriptOpSetPositionReg(ScriptCtx* ctx) {
    u8 axis;
    s8 index;
    s32 value;
    Entity* ent;
    EntityData* data;

    SCRIPT_READ8(axis);
    index = ScriptReadS8();
    value = ctx->regs[index];
    ent = ctx->entity;
    data = ent->data;
    switch (axis) {
    case AXIS_X:
        ent->matrix.t[0] = value;
        data->pathState.x = value;
        break;
    case AXIS_Y:
        ent->matrix.t[1] = value;
        data->pathState.y = value;
        break;
    case AXIS_Z:
        ent->matrix.t[2] = value;
        data->pathState.z = value;
        break;
    }
    return 1;
}

// Drives `axis` (AXIS_*) at moveSpeed times register 12 over 256, with
// the sign of pad 0's axis `padAxis` (0 when it is centred).
s32 ScriptOpSetTargetSpeedFromPad(ScriptCtx* ctx) {
    u8 axis;
    u8 padAxis;
    s32 value;
    EntityData* data;
    s16 scale;

    axis = ScriptReadU8();
    SCRIPT_READ8(padAxis);
    data = ctx->entity->data;
    scale = ctx->regs[12];
    switch (padAxis) {
    case SCRIPT_STICK_RIGHT_X:
        value = g_Pads[0].rightX;
        break;
    case SCRIPT_STICK_RIGHT_Y:
        value = g_Pads[0].rightY;
        break;
    case SCRIPT_STICK_LEFT_X:
        value = g_Pads[0].leftX;
        break;
    case SCRIPT_STICK_LEFT_Y:
        value = g_Pads[0].leftY;
        break;
    default:
        g_ErrorCount++;
        return 1;
    }
    if (value > 0) {
        value = 0x80;
    }
    if (value < 0) {
        value = -0x80;
    }
    value = FixedMulShift(data->props.moveSpeed * scale, value, 15);
    switch (axis) {
    case AXIS_X:
        data->props.velocity[0].targetSpeed = value;
        data->props.flags |= PROPS_DRIVE_X;
        break;
    case AXIS_Y:
        data->props.velocity[1].targetSpeed = value;
        data->props.flags |= PROPS_DRIVE_Y;
        break;
    case AXIS_Z:
        data->props.velocity[2].targetSpeed = value;
        data->props.flags |= PROPS_DRIVE_Z;
        break;
    }
    return 1;
}

s32 ScriptOpScatterParts(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    EntityData* data;
    Entity* child;
    s32 rise;
    s32 spread;
    s32 riseMin;
    s32 spreadMin;

    rise = -ScriptReadS16();
    spread = ScriptReadS16();
    data = ent->data;
    data->props.gravityScale = ScriptReadS16();
    data->props.scatterGlowScale =
        FixedMulShift(data->props.scale, ScriptReadU16(), 8);
    data->props.facingTarget = data->props.facingAngle;
    riseMin = rise >> 1;
    spreadMin = -spread;
    for (child = ent->parts; child != NULL; child = child->next) {
        child->scaleXY.half[0] = 0x1000;
        child->scaleXY.half[1] = 0x1000;
        child->scaleZ = 0x1000;
        child->rotX = 0;
        child->unk40 = 0;
        child->unk42 = 0;
        child->flagsKind.half[0] |= PART_SCATTERED;
        child->velX = FIXED(RngRange(spreadMin, spread));
        child->velY = FIXED(RngRange(riseMin, rise));
        child->velZ = FIXED(RngRange(spreadMin, spread));
    }
    SfxPlayVoice(0, SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
    return 1;
}

s32 ScriptOpSetCameraFocus(ScriptCtx* ctx) {
    s32 depth = ScriptReadS16();
    u8 which;

    g_CameraFocusDepthTarget = depth;
    SCRIPT_READ8(which);
    g_CameraFocusEntity = ScriptSelectEntity(ctx->entity, which);
    return 1;
}

Entity* CameraFocusGet(void) {
    Entity* ent;
    EntityData* data;

    g_CameraPathMode &= ~CAMERA_PATH_TRACK_HEIGHT;
    if (g_CameraFocusEntity != NULL) {
        ent = g_CameraFocusEntity;
    } else if (g_RigHeldActor != NULL && (data = g_RigHeldActor->data,
                                          data->props.grabFlags & GRAB_SWING)) {
        g_CameraPathMode |= CAMERA_PATH_TRACK_HEIGHT;
        ent = g_PlayerEntity;
    } else {
        ent = g_PlayerEntity;
    }
    return ent;
}

// Damages the entity `flags & 0x7F` selects: with SCRIPT_DAMAGE_VALUE by
// `value`, else by the attack of the entity `value` selects.
s32 ScriptOpDamage(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    EntityData* data;
    s32 flags;
    s16 value;
    Entity* target;
    Entity* source;
    EntityData* sourceData;

    flags = ScriptReadU8();
    value = ScriptReadS16();
    target = ScriptSelectEntity(ent, flags & 0x7F);
    if (target == NULL) {
        return 1;
    }
    data = target->data;
    if (flags & SCRIPT_DAMAGE_VALUE) {
        EntityApplyDamage(data, -value);
        return 1;
    }
    source = ScriptSelectEntity(ent, value);
    if (source == NULL) {
        return 1;
    }
    sourceData = source->data;
    EntityApplyDamage(data, -sourceData->props.attack);
    return 1;
}

s32 ScriptOpRespawnAtCheckpoint(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;

    PathPlace(&data->pathState, g_CheckpointPath[0], g_CheckpointPoint[0],
              g_CheckpointStep[0]);
    CameraPathUpdate(data, &g_CameraPose, CAMERA_PATH_SNAP);
    data->flags.half[0] = 0;
    SpawnPointsRestore();
    ScriptGlobalsRestore();
    return 1;
}

s32 ScriptOpStartScreenFeedbackPulse(ScriptCtx* ctx) {
    ScreenFeedbackPulseStart(ScriptReadU16());
    return 1;
}

void ScreenFeedbackPulseStart(s32 count) {
    g_ScreenFeedbackPulseActive = 1;
    g_ScreenFeedbackBlend = 1;
    g_ScreenFeedbackColor[0] = 0x60;
    g_ScreenFeedbackColor[1] = 0x20;
    g_ScreenFeedbackColor[2] = 0x20;
    g_ScreenFeedbackPulseTimer = count;
    //! @bug g_ScreenFeedbackPulsePhaseScale is not reset: the first tick takes
    //! the scale, green and blue from where the last pulse left it.
    g_ScreenFeedbackPulsePhaseX = 0;
    g_ScreenFeedbackPulsePhaseY = 0;
    g_ScreenFeedbackScale = 0xE6;
    g_ScreenFeedbackDx = 0;
    g_ScreenFeedbackDy = 0;
}

void ScreenFeedbackPulseTick(void) {
    s32 phaseY;
    s32 phaseScale;
    s32 sine;
    s32 rumble;
    s32 faded;

    if (g_ScreenFeedbackPulseActive == 0) {
        return;
    }
    phaseY = g_ScreenFeedbackPulsePhaseY;
    g_ScreenFeedbackDx =
        g_SinCosTable[g_ScreenFeedbackPulsePhaseX & 0xFFF] >> 26;
    g_ScreenFeedbackDy = g_SinCosTable[phaseY & 0xFFF] >> 26;
    g_ScreenFeedbackScale =
        (g_SinCosTable[g_ScreenFeedbackPulsePhaseScale & 0xFFF] >> 24) + 0x100;
    g_ScreenFeedbackColor[1] =
        (g_SinCosTable[g_ScreenFeedbackPulsePhaseScale & 0xFFF] >> 24) + 0x20;
    g_ScreenFeedbackColor[2] =
        (g_SinCosTable[g_ScreenFeedbackPulsePhaseScale & 0xFFF] >> 24) + 0x20;
    phaseY = (phaseY - 0x6C) & 0xFFF;
    phaseScale = (phaseY + 0xA4) & 0xFFF;
    sine = g_SinCosTable[phaseScale] >> 16;
    g_ScreenFeedbackPulsePhaseX = (g_ScreenFeedbackPulsePhaseX + 0x38) & 0xFFF;
    g_ScreenFeedbackPulsePhaseY = phaseY;
    g_ScreenFeedbackPulsePhaseScale = phaseScale;
    sine = ABS(sine);
    rumble = (sine >> 5) + 0x40;
    if (rumble > 0xFF) {
        rumble = 0xFF;
    }
    PadRumbleSmall(0, 3, rumble);
    PadRumbleBig(0, 3, 0x50);
    if (--g_ScreenFeedbackPulseTimer < 0) {
        faded = 0;
        g_ScreenFeedbackColor[0] += g_ScreenFeedbackPulseTimer * 8;
        g_ScreenFeedbackColor[1] += g_ScreenFeedbackPulseTimer * 8;
        g_ScreenFeedbackColor[2] += g_ScreenFeedbackPulseTimer * 8;
        if (g_ScreenFeedbackColor[0] < 0) {
            g_ScreenFeedbackColor[0] = 0;
            faded = 1;
        }
        if (g_ScreenFeedbackColor[1] < 0) {
            g_ScreenFeedbackColor[1] = 0;
            faded++;
        }
        if (g_ScreenFeedbackColor[2] < 0) {
            g_ScreenFeedbackColor[2] = 0;
            faded++;
        }
        if (faded == 3) {
            g_ScreenFeedbackBlend = SCREEN_FEEDBACK_OFF;
            g_ScreenFeedbackPulseActive = 0;
        }
    }
}

s32 ScriptOpSpawnParticlesInBox(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    s32 offset[3];
    s32 range[3];
    s32 pos[3];
    s32 vel[3];
    s32 count;
    s32 slot;
    s32 i;
    Particle* node;

    offset[0] = FIXED(ScriptReadS16());
    offset[1] = FIXED(ScriptReadS16());
    offset[2] = FIXED(ScriptReadS16());
    range[0] = ScriptReadS16();
    range[1] = ScriptReadS16();
    range[2] = ScriptReadS16();
    // The seventh 16 bit operand is unused.
    g_ScriptPc += 2;
    count = ScriptReadU8();
    slot = ScriptReadU8();
    //! @bug The random point is picked once, before the loop: every particle
    //! starts on it (ScriptOpSpawnParticlesOutward and
    //! ScriptOpSpawnParticlesOnShell pick one per particle).
    pos[0] = ent->matrix.t[0] + offset[0] + FIXED(RngBelow(range[0]));
    pos[1] = ent->matrix.t[1] + offset[1] + FIXED(RngBelow(range[1]));
    pos[2] = ent->matrix.t[2] + offset[2] + FIXED(RngBelow(range[2]));
    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    for (i = 0; i < count; i++) {
        node = ParticleSpawn(slot, pos, vel, PARTICLE_LOOP | PARTICLE_FADE_END);
        if (node != NULL) {
            node->color.c.life = 30;
            node->color.c.r = 0x80;
            node->color.c.g = 0x80;
            node->color.c.b = 0x80;
            node->color.c.step[0] = -8;
            node->color.c.step[1] = -8;
            node->color.c.step[2] = -8;
        }
    }
    return 1;
}

s32 ScriptOpSpawnParticlesOutward(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    s32 base[3];
    s32 range[2];
    s32 pos[3];
    s32 vel[3];
    s32 speed;
    s32 count;
    s32 slot;
    s32 scaleMin;
    s32 scaleMax;
    s32 i;
    s32 pitch;
    s16 yaw;
    s32* sinCos;
    Particle* node;

    base[0] = FIXED(ScriptReadS16()) + ent->matrix.t[0];
    base[1] = FIXED(ScriptReadS16()) + ent->matrix.t[1];
    base[2] = FIXED(ScriptReadS16()) + ent->matrix.t[2];
    range[0] = ScriptReadS16();
    range[1] = ScriptReadS16();
    speed = ScriptReadS16();
    count = ScriptReadU8();
    slot = ScriptReadU8();
    scaleMin = ScriptReadU8() << 3;
    scaleMax = ScriptReadU8() << 3;
    for (i = 0; i < count; i++) {
        pitch = RngNext();
        yaw = (pitch >> 12) & 0xFFF;
        pitch &= 0xFFF;
        pos[0] = 0;
        pos[2] = RngRange(range[0], range[1]);
        sinCos = &g_SinCosTable[pitch];
        pos[1] = ((*sinCos >> 16) * pos[2]) >> 12;
        pos[2] = ((s16)*sinCos * pos[2]) >> 12;
        VectorRotateY(pos, yaw);
        if (speed != 0) {
            vel[0] = 0;
            vel[2] = speed;
            vel[1] = ((*sinCos >> 16) * vel[2]) >> 12;
            vel[2] = ((s16)*sinCos * vel[2]) >> 12;
            VectorRotateY(vel, yaw);
            vel[0] <<= 12;
            vel[1] <<= 12;
            vel[2] <<= 12;
        } else {
            vel[0] = 0;
            vel[1] = 0;
            vel[2] = 0;
        }
        pos[0] = base[0] + FIXED(pos[0]);
        pos[1] = base[1] + FIXED(pos[1]);
        pos[2] = base[2] + FIXED(pos[2]);
        node = ParticleSpawn(slot, pos, vel, PARTICLE_LOOP | PARTICLE_FADE_END);
        if (node != NULL) {
            node->color.c.life = 30;
            node->color.c.r = 0x80;
            node->color.c.g = 0x80;
            node->color.c.b = 0x80;
            node->color.c.step[0] = -8;
            node->color.c.step[1] = -8;
            node->color.c.step[2] = -8;
            node->sprite->scale = RngRange(scaleMin, scaleMax);
        }
    }
    return 1;
}

s32 ScriptOpSpawnParticlesOnShell(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    s32 base[3];
    s32 range[2];
    s32 pos[3];
    s32 vel[3];
    s32 count;
    s32 slot;
    s32 i;
    Particle* node;

    base[0] = FIXED(ScriptReadS16()) + ent->matrix.t[0];
    base[1] = FIXED(ScriptReadS16()) + ent->matrix.t[1];
    base[2] = FIXED(ScriptReadS16()) + ent->matrix.t[2];
    range[0] = ScriptReadS16();
    range[1] = ScriptReadS16();
    // The sixth 16 bit operand is unused.
    g_ScriptPc += 2;
    count = ScriptReadU8();
    slot = ScriptReadU8();
    for (i = 0; i < count; i++) {
        pos[0] = 0;
        pos[1] = 0;
        pos[2] = RngRange(range[0], range[1]);
        VectorRotateX(pos, RngNext() & 0xFFF);
        VectorRotateY(pos, RngNext() & 0xFFF);
        vel[0] = 0;
        vel[1] = 0;
        vel[2] = 0;
        pos[0] += base[0];
        pos[1] += base[1];
        pos[2] += base[2];
        node = ParticleSpawn(slot, pos, vel, PARTICLE_LOOP | PARTICLE_FADE_END);
        if (node != NULL) {
            node->color.c.life = 30;
            node->color.c.r = 0x80;
            node->color.c.g = 0x80;
            node->color.c.b = 0x80;
            node->color.c.step[0] = -8;
            node->color.c.step[1] = -8;
            node->color.c.step[2] = -8;
        }
    }
    return 1;
}

s32 ScriptOpSkipByte(ScriptCtx* ctx) {
    g_ScriptPc++;
    return 1;
}

s32 ScriptOpSkipString(ScriptCtx* ctx) {
    u8 c;

    do {
        c = *g_ScriptPc;
        g_ScriptPc++;
    } while (c != 0);
    return 1;
}

s32 ScriptOpAddRigEnergy(ScriptCtx* ctx) {
    RigEnergyAdd(ScriptReadS16());
    return 1;
}

// Loads the id of the entity's spawn point (0 without one) into register
// `op & 0xF`, or with SCRIPT_STORE stores that register as the id.
s32 ScriptOpSpawnPointId(ScriptCtx* ctx) {
    s32 op = ScriptReadU8();
    //! @bug The mask lets register 15 through, which is `entity`: the id read
    //! into it leaves the thread on a bad entity.
    s32 index = op & 0xF;
    EntityData* data = ctx->entity->data;

    if (op & SCRIPT_STORE) {
        if (data->spawnPoint != NULL) {
            data->spawnPoint->id = ctx->regs[index];
        }
    } else if (data->spawnPoint != NULL) {
        ctx->regs[index] = data->spawnPoint->id;
    } else {
        ctx->regs[index] = 0;
    }
    return 1;
}

// The actor the Rig holds hits its contact (not Wex): it pushes the contact
// and, faster than 400, damages it. PROPS_RIG_CONTACT on both keeps the
// hit from repeating while either still has it from the tick before.
s32 ScriptOpRigHeldImpact(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    EntityData* data = ent->data;
    Entity* other = data->contact;
    EntityData* otherData;
    VECTOR velocity;
    s32 n;

    if (other == NULL) {
        return 1;
    }
    otherData = other->data;
    if (otherData->pathState.flags.half[0] & PATH_STATE_NO_RIG_IMPACT) {
        return 1;
    }
    if (ent != g_RigHeldActor) {
        return 1;
    }
    if (other == g_PlayerEntity) {
        return 1;
    }
    if (!(otherData->props.flags & PROPS_RIG_CONTACT) &&
        !(otherData->props.prevFlags & PROPS_RIG_CONTACT)) {
        if (!(otherData->props.flags & PROPS_NO_PUSH)) {
            otherData->props.velocity[0].moveAdd +=
                data->props.velocity[0].motion >> 1;
            otherData->props.velocity[1].moveAdd +=
                data->props.velocity[1].motion >> 1;
            otherData->props.velocity[2].moveAdd +=
                data->props.velocity[2].motion >> 1;
            otherData->props.velocity[0].speedAdd +=
                data->props.velocity[0].motion >> 2;
            otherData->props.velocity[1].speedAdd +=
                data->props.velocity[1].motion >> 2;
            otherData->props.velocity[2].speedAdd +=
                data->props.velocity[2].motion >> 2;
            otherData->props.flags &=
                ~(PROPS_LANDED | PROPS_ON_GROUND | PROPS_ON_SOLID);
            otherData->props.prevFlags &=
                ~(PROPS_LANDED | PROPS_ON_GROUND | PROPS_ON_SOLID);
        }
        velocity.vx = data->props.velocity[0].motion;
        velocity.vy = data->props.velocity[1].motion;
        velocity.vz = data->props.velocity[2].motion;
        if (ApproxDist3d(&velocity) > 0x190000) {
            otherData->props.flags |= PROPS_RIG_IMPACT;
            if (EntityApplyDamage(
                    otherData, -0x14D - data->props.heldImpactDamage) == 0) {
                for (n = otherData->dropCount; n != 0; n--) {
                    ActorCreateAtParent(
                        other, ACTOR_CLASS_EXTRA_LIFE, EXTRA_LIFE_ENERGY);
                }
            }
        }
    }
    data->props.flags |= PROPS_RIG_CONTACT;
    otherData->props.flags |= PROPS_RIG_CONTACT;
    return 1;
}

// Also holds for an entity without a spawn point.
s32 ScriptOpIfSpawnPointInitialized(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;

    if (data->spawnPoint != NULL &&
        !(data->spawnPoint->flags & SPAWN_INITIALIZED)) {
        ScriptSkipInstruction();
    }
    return 1;
}

// Register `flags & 0x7F` gets how near the entity is to the source of a
// camera shake one tick old (g_CameraShakeTimer 1, or with SCRIPT_SHAKE_ANY
// also -1, a negative one): 10000 less the distance, 0 from that far or with no
// shake.
s32 ScriptOpGetShakeProximity(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    s32 flags;
    s32 proximity;
    s32 dist;
    VECTOR delta;

    flags = ScriptReadU8();
    proximity = 0;
    if (g_CameraShakeTimer == 1 ||
        ((flags & SCRIPT_SHAKE_ANY) && g_CameraShakeTimer == -1)) {
        delta.vx = (ent->matrix.t[0] - g_ShakeSource[0]) >> 12;
        delta.vy = (ent->matrix.t[1] - g_ShakeSource[1]) >> 12;
        delta.vz = (ent->matrix.t[2] - g_ShakeSource[2]) >> 12;
        dist = ApproxDist3d(&delta);
        if (dist < 10000) {
            proximity = 10000 - dist;
        }
    }
    ctx->regs[flags & 0x7F] = proximity;
    return 1;
}

s32 ScriptOpSetSpriteScreen(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    Particle* node;

    if (ent->flagsKind.half[1] != ENTITY_KIND_SPRITE) {
        return 1;
    }
    node = ent->sprite;
    if (node == NULL) {
        return 1;
    }
    node->sprite->flags |= SPRITE_SCREEN;
    return 1;
}

s32 ScriptOpIfHeldByRig(ScriptCtx* ctx) {
    s32 flags;
    Entity* ent;
    EntityData* data;
    s32 set;

    flags = ScriptReadU8();
    ent = ScriptSelectEntity(ctx->entity, flags & 0x7F);
    if (ent != NULL) {
        data = ent->data;
        set = 0;
        if (data->props.flags & PROPS_HELD) {
            set = 1;
        }
        if (flags & SCRIPT_NOT) {
            set = !set;
        }
        if (set) {
            return 1;
        }
        ScriptSkipInstruction();
    }
    return 1;
}

s32 ScriptOpClearLifeGlobals(ScriptCtx* ctx) {
    ScriptGlobalsClearLife();
    return 1;
}

// Takes no operand: HudPositionGet turns register 4 into a HUD position in
// registers 4 and 5.
s32 ScriptOpGetHudPosition(ScriptCtx* ctx) {
    HudPositionGet(ctx->regs[4], &ctx->regs[4], &ctx->regs[5]);
    return 1;
}

// Stores a halfword (or the register it names, SCRIPT_TEX_ANIM_REG) into field
// `flags & 0x3F` of the entity's animated texture `index`, or of all of them
// when `index` is negative; SCRIPT_TEX_ANIM_LEVEL takes the level's instead.
s32 ScriptOpSetTexAnim(ScriptCtx* ctx) {
    s32 flags;
    s32 index;
    s32 value;
    EntityData* data;
    s32 count;
    TexAnim* node;

    flags = ScriptReadU8();
    index = ScriptReadS8();
    value = ScriptReadS16();
    data = ctx->entity->data;
    if (flags & SCRIPT_TEX_ANIM_LEVEL) {
        count = g_LevelTexAnimCount;
        node = g_LevelTexAnims;
    } else {
        count = data->texAnimCount;
        node = data->texAnims;
    }
    if (index >= count) {
        return 1;
    }
    if (index >= 0) {
        while (index != 0) {
            node = node->next;
            index--;
        }
        count = index + 1;
    } else {
        index = 0;
    }
    if (flags & SCRIPT_TEX_ANIM_REG) {
        value = ctx->regs[value];
    }
    for (; index < count; index++, node = node->next) {
        switch (flags & 0x3F) {
        case 0:
            node->frame = value;
            node->flags |= TEX_ANIM_REFRESH;
            break;
        case 1:
            node->frameStep = value;
            break;
        case 2:
            node->scrollX = value;
            node->flags |= TEX_ANIM_REFRESH;
            break;
        case 3:
            node->scrollY = value;
            node->flags |= TEX_ANIM_REFRESH;
            break;
        case 4:
            node->scrollStepX = value;
            break;
        case 5:
            node->scrollStepY = value;
            break;
        }
    }
    return 1;
}

s32 ScriptOpGetContactBox(ScriptCtx* ctx) {
    s32 field = ScriptReadU8();
    s32 dst = ScriptReadU8();
    EntityData* data = ctx->entity->data;
    //! @bug With SCRIPT_CONTACT and no contact this reads through a NULL
    //! pointer.
    EntityData* owner = (field & SCRIPT_CONTACT) ? data->contact->data : data;
    CollisionBox* box = owner->contactBox;
    s32 value;

    switch (field & 0x7F) {
    case 0:
        value = box->bounds.min[0];
        break;
    case 1:
        value = box->bounds.min[1];
        break;
    case 2:
        value = box->bounds.min[2];
        break;
    case 3:
        value = box->bounds.max[0];
        break;
    case 4:
        value = box->bounds.max[1];
        break;
    case 5:
        value = box->bounds.max[2];
        break;
    case 6:
        value = box->id;
        break;
    default:
        value = 0;
        break;
    }
    ctx->regs[dst] = value;
    return 1;
}

s32 ScriptOpGetDistance3d(ScriptCtx* ctx) {
    u8 which;
    s32 dst;
    Entity* ent;
    Entity* target;
    EntityData* data;
    EntityData* other;
    VECTOR delta;

    ent = ctx->entity;
    SCRIPT_READ8(which);
    data = ent->data;
    dst = ScriptReadU8();
    target = ScriptSelectEntity(ent, which);
    if (target == NULL) {
        g_ErrorCount++;
        return 1;
    }
    other = target->data;
    delta.vx = (other->pathState.x - data->pathState.x) >> 12;
    delta.vy = (other->pathState.y - data->pathState.y) >> 12;
    delta.vz = (other->pathState.z - data->pathState.z) >> 12;
    ctx->regs[dst] = ApproxDist3d(&delta);
    return 1;
}

// A test with an effect: when it holds it sets EDGE_HANGING, without which
// ScriptOpPlaceOnSolidEdge does nothing.
s32 ScriptOpIfFacingSolidEdge(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    s32 flags = data->props.edgeFlags;
    s16 result = 0;

    if (flags & EDGE_FOUND) {
        if (data->props.edgeSide == -1) {
            if (data->props.facing == -1) {
                result = (flags & EDGE_AT_FRONT) != 0;
            }
        } else if (data->props.facing == 1 && (flags & EDGE_AT_BACK)) {
            result = 1;
        }
    }
    if (!result) {
        ScriptSkipInstruction();
    } else {
        data->props.edgeFlags |= EDGE_HANGING;
    }
    return 1;
}

// Puts the entity at the edge of the solid props.edgeSolid that
// ScriptOpIfFacingSolidEdge found, `step` tenths of its height below the
// solid's top (SCRIPT_EDGE_FROM_HANG: 10 less; negative: its whole height), at
// its speeds.
s32 ScriptOpPlaceOnSolidEdge(ScriptCtx* ctx) {
    s32 mode;
    s32 step;
    EntityData* data;
    EntityData* solid;
    s32 dist;
    EntityTarget measure;

    mode = ScriptReadU8();
    step = ScriptReadU8();
    step = ctx->regs[step];
    data = ctx->entity->data;
    if (data->pathState.paths == 0 || !(data->props.edgeFlags & EDGE_HANGING)) {
        return 1;
    }
    solid = data->props.edgeSolid->data;
    if (mode == SCRIPT_EDGE_FROM_HANG) {
        step = 10 - step;
    }
    if (step < 0) {
        data->pathState.y =
            solid->pathState.y - FIXED(solid->pathState.height) +
            FIXED(data->pathState.height);
    } else {
        data->pathState.y =
            solid->pathState.y - FIXED(solid->pathState.height) +
            FIXED(data->pathState.height * step / 10);
    }
    dist = PathStateMeasure(&data->pathState, &solid->pathState, &measure);
    if (measure.side == -1) {
        dist = -dist;
    }
    if (data->props.edgeSide == -1) {
        dist += (solid->props.width + data->props.width) << 11;
        if (step >= 0 && step < 6) {
            dist -= FIXED(data->props.width) * (5 - step) / 5;
        }
    } else {
        dist -= (solid->props.width + data->props.width) << 11;
        if (step >= 0 && step < 6) {
            dist += FIXED(data->props.width) * (5 - step) / 5;
        }
    }
    PathMove(&data->pathState, dist, data->props.width);
    data->props.velocity[0].speed = solid->props.velocity[0].speed;
    data->props.velocity[1].speed = solid->props.velocity[1].speed;
    data->props.velocity[2].speed = solid->props.velocity[2].speed;
    data->props.velocity[0].targetSpeed = solid->props.velocity[0].targetSpeed;
    data->props.velocity[1].targetSpeed = solid->props.velocity[1].targetSpeed;
    data->props.velocity[2].targetSpeed = solid->props.velocity[2].targetSpeed;
    data->props.velocity[0].speedAdd = 0;
    data->props.velocity[1].speedAdd = 0;
    data->props.velocity[2].speedAdd = 0;
    data->props.fallDistance = 0;
    return 1;
}

s32 ScriptOpSkipNext(ScriptCtx* ctx) {
    ScriptSkipInstruction();
    return 1;
}

s32 ScriptOpGetPartPosition(ScriptCtx* ctx) {
    Entity* ent = ctx->entity;
    s32 part;
    s32 i;
    s32 xIndex;
    s32 yIndex;
    s32 zIndex;
    Entity* child;
    EntityData* data;
    VECTOR offset;

    part = (s8)*g_ScriptPc;
    g_ScriptPc++;
    xIndex = ScriptReadS8();
    yIndex = ScriptReadS8();
    zIndex = ScriptReadS8();
    i = part;
    ent = ScriptSelectEntity(ent, ScriptReadS8());
    if (ent == NULL) {
        return 1;
    }
    child = ent->parts;
    data = ent->data;
    while (i-- != 0) {
        if (child->next == NULL) {
            break;
        }
        child = child->next;
    }
    gte_SetRotMatrix(&ent->matrix);
    gte_ldlvl(child->matrix.t);
    gte_rtir();
    gte_stlvnl(&offset);
    if (xIndex != -1) {
        ctx->regs[xIndex] = FIXED(offset.vx) + data->pathState.x;
    }
    if (yIndex != -1) {
        ctx->regs[yIndex] = FIXED(offset.vy) + data->pathState.y;
    }
    if (zIndex != -1) {
        ctx->regs[zIndex] = FIXED(offset.vz) + data->pathState.z;
    }
    return 1;
}

s32 ScriptOpGetFrameCount(ScriptCtx* ctx) {
    u8 index = *g_ScriptPc;

    g_ScriptPc++;
    ctx->regs[index] = g_LogicFrameCount;
    return 1;
}

s32 ScriptOpPlaceAtSpawnPoint(ScriptCtx* ctx) {
    Entity* ent;
    EntityData* data;
    SpawnPoint* node;
    s32 distIndex;
    s32 heightIndex;

    ent = ctx->entity;
    distIndex = ScriptReadS8();
    heightIndex = ScriptReadS8();
    // The third operand byte is unused.
    g_ScriptPc++;
    data = ent->data;
    node = data->spawnPoint;
    if (node == NULL) {
        return 1;
    }
    data->pathState.path = data->pathState.paths + node->pathIndex;
    data->pathState.point = node->point;
    data->pathState.step = node->step;
    PathPointEval(&data->pathState);
    PathMove(&data->pathState, ctx->regs[distIndex], 0);
    ent->matrix.t[1] = data->pathState.y =
        FIXED(node->y) + ctx->regs[heightIndex];
    return 1;
}

s32 ScriptOpGetSpawnPointDistance(ScriptCtx* ctx) {
    s32 pos[3];
    EntityData* data;
    SpawnPoint* node;
    s32 dst;
    s32 value;

    data = ctx->entity->data;
    dst = ScriptReadU8();
    value = 0;
    node = data->spawnPoint;
    if (node != NULL) {
        pos[0] = FIXED(node->x);
        pos[2] = FIXED(node->z);
        value = PathSignedDistance(&data->pathState, pos);
    }
    ctx->regs[dst] = value >> 12;
    return 1;
}

// Memory card `bu00:`, the result in register `index` (SCRIPT_CARD_RECHECK sets
// none). POLL, on a new card (or after FORMAT or RECHECK), reads the start of
// the save: CARD_OK, CARD_NO_FILE when its unk4 is set, or, with no readable
// save, CARD_STATE_FULL or CARD_STATE_ROOM. It gives CARD_NONE with no card and
// the last state otherwise. LOAD copies the save into
// g_ScriptGlobals.words[0..11], SAVE writes them (creating the file).
s32 ScriptOpMemoryCard(ScriptCtx* ctx) {
    CardSave saved;
    s32 mode;
    s32 index;
    s32 blocks;
    // One local for the card state and every counter: the ROM keeps them all
    // in $v1, and only their merged references outrank the file size.
    s32 i;

    mode = ScriptReadU8();
    index = ScriptReadU8();
    switch (mode) {
    case SCRIPT_CARD_POLL:
        if (s_CardState == CARD_NEW) {
            i = CARD_NEW;
        } else {
            i = CardPollSwEvent();
        }
        switch (i) {
        case CARD_NEW:
            s_CardState =
                CardReadFile(s_CardSaveName, s_CardChannel, &saved, 8);
            if (s_CardState == CARD_OK) {
                if (saved.unk4 != 0) {
                    s_CardState = CARD_NO_FILE;
                }
            } else if (
                (s_CardState == CARD_ERROR) || (s_CardState == CARD_NO_FILE)) {
                i = CardListFiles(s_CardDevice, g_CardFiles);
                blocks = 0;
                for (i--; i >= 0; i--) {
                    blocks += (g_CardFiles[i].size + CARD_BLOCK_SIZE - 1) /
                              CARD_BLOCK_SIZE;
                }
                if (blocks >= CARD_BLOCKS) {
                    s_CardState = CARD_STATE_FULL;
                } else {
                    s_CardState = CARD_STATE_ROOM;
                }
            }
            break;
        case CARD_NONE:
            s_CardState = i;
            CardCheckStart(s_CardChannel);
            break;
        case CARD_BUSY:
            break;
        default:
            CardCheckStart(s_CardChannel);
            break;
        }
        ctx->regs[index] = s_CardState;
        break;
    case SCRIPT_CARD_LOAD:
        while (CardPollSwEvent() != CARD_IDLE) {
        }
        s_CardState = CardReadFile(
            s_CardSaveName, s_CardChannel, &s_CardSave, sizeof(s_CardSave));
        if (s_CardState == CARD_OK) {
            if (s_CardSave.unk4 != 0) {
                s_CardState = CARD_NO_FILE;
            } else {
                for (i = 0; i < 12; i++) {
                    g_ScriptGlobals.words[i] = s_CardSave.words[i];
                }
            }
        }
        ctx->regs[index] = s_CardState;
        break;
    case SCRIPT_CARD_SAVE:
        while (CardPollSwEvent() != CARD_IDLE) {
        }
        s_CardState = CardReadFile(s_CardSaveName, s_CardChannel, &saved, 8);
        //! @bug Only 8 bytes of the save are read into `saved`: the unk8 the
        //! test below takes is whatever the stack held, and a larger one goes
        //! into the save.
        if (s_CardState == CARD_NO_FILE) {
            s_CardState = CardCreateFile(
                s_CardSaveName, s_CardChannel, sizeof(s_CardSave));
        } else if (saved.unk8 > s_CardSave.unk8) {
            s_CardSave.unk8 = saved.unk8;
        }
        if (s_CardState != CARD_OK) {
            ctx->regs[index] = s_CardState;
            return 1;
        }
        for (i = 0; i < 12; i++) {
            s_CardSave.words[i] = g_ScriptGlobals.words[i];
        }
        ctx->regs[index] = s_CardState = CardWriteFile(
            s_CardSaveName, s_CardChannel, &s_CardSave, sizeof(s_CardSave));
        break;
    case SCRIPT_CARD_FORMAT:
        while (CardPollSwEvent() != CARD_IDLE) {
        }
        s_CardState = CardFormat(s_CardDevice);
        ctx->regs[index] = s_CardState = CardCheckFormat(s_CardChannel);
        // Falls through: a formatted card is read again too.
    case SCRIPT_CARD_RECHECK:
        s_CardState = CARD_NEW;
        break;
    }
    return 1;
}

s32 ScriptOpClearSurface(ScriptCtx* ctx) {
    EntityData* data = ctx->entity->data;
    u8 surface = *g_ScriptPc;

    g_ScriptPc++;
    if (data->pathState.surface == surface) {
        data->pathState.surface = 0;
    }
    return 1;
}

s32 ScriptOpSetMusicVolume(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    g_ScriptGlobals.vars.musicVolume = ctx->regs[index];
    CdMusicApplyVolume();
    return 1;
}

void BossHealthBarDraw(Entity* ent) {
    if (g_ScriptGlobals.vars.levelFlags & LEVEL_FLAG_BOSS_BAR_TOP) {
        HudEnemyGaugeDraw(
            g_BossBarIcon, HUD_PANEL_TOP | HUD_PANEL_IN, NULL, &g_BossGauge, 0);
    } else {
        HudEnemyGaugeDraw(g_BossBarIcon, HUD_PANEL_IN, NULL, &g_BossGauge, 0);
    }
}

// The bar's icon is in register `index` and its full length is the VCIB
// record's hit points. SCRIPT_BOSS_BAR_SET_UP steps the gauge once toward 0, it
// does not reset it: the needle starts where the last boss left it.
// SCRIPT_BOSS_BAR_DRAW has the pause draw the bar too.
s32 ScriptOpBossHealthBar(ScriptCtx* ctx) {
    EntityData* data;
    s32 mode;
    u8 index;
    s32 icon;
    s32 hitPoints;

    mode = *g_ScriptPc;
    // The second operand byte is unused.
    g_ScriptPc += 2;
    SCRIPT_READ8(index);
    data = ctx->entity->data;
    icon = ctx->regs[index];
    hitPoints = data->props.hitPoints;
    switch (mode) {
    case SCRIPT_BOSS_BAR_SET_UP:
        g_BossBarIcon = icon;
        g_BossBarMaxHitPoints = ctx->record->hitPoints;
        HudGaugeUpdate(&g_BossGauge, 0);
        break;
    case SCRIPT_BOSS_BAR_DRAW:
        data->pauseDraw = BossHealthBarDraw;
        HudGaugeUpdate(
            &g_BossGauge, (hitPoints * HUD_GAUGE_MAX) / g_BossBarMaxHitPoints);
        if (g_ScriptGlobals.vars.levelFlags & LEVEL_FLAG_BOSS_BAR_TOP) {
            HudEnemyGaugeDraw(g_BossBarIcon, HUD_PANEL_TOP | HUD_PANEL_IN, NULL,
                              &g_BossGauge, 0);
        } else {
            HudEnemyGaugeDraw(
                g_BossBarIcon, HUD_PANEL_IN, NULL, &g_BossGauge, 0);
        }
        break;
    }
    return 1;
}

s32 ScriptOpAddCollisionBoxReg(ScriptCtx* ctx) {
    KxpsBox box;
    VECTOR offset;
    Entity* ent;
    EntityData* data;
    u8 widthIndex;
    u8 heightIndex;
    s32 width;
    s32 height;

    ent = ctx->entity;
    box.type = ScriptReadU8();
    box.id = ScriptReadU8();
    // The third operand byte is unused.
    g_ScriptPc++;
    SCRIPT_READ8(widthIndex);
    SCRIPT_READ8(heightIndex);
    width = ctx->regs[widthIndex];
    height = ctx->regs[heightIndex];
    data = ent->data;
    if (data->flags.half[0] & ENTITY_NEW) {
        return 1;
    }
    offset.vx = 0;
    offset.vy = -height;
    offset.vz = 0;
    box.halfX = width;
    box.halfZ = width;
    box.halfY = height;
    box.centerX.half =
        (ent->matrix.m[0][0] * offset.vx + ent->matrix.m[0][1] * offset.vy +
         ent->matrix.m[0][2] * offset.vz) >>
        12;
    box.centerY.half =
        (ent->matrix.m[1][0] * offset.vx + ent->matrix.m[1][1] * offset.vy +
         ent->matrix.m[1][2] * offset.vz) >>
        12;
    box.centerZ.half =
        (ent->matrix.m[2][0] * offset.vx + ent->matrix.m[2][1] * offset.vy +
         ent->matrix.m[2][2] * offset.vz) >>
        12;
    CollisionBoxAdd(ent->data, ent->matrix.t, &box);
    return 1;
}

s32 ScriptOpRumblePad(ScriptCtx* ctx) {
    s32 port;
    s32 motor;
    s32 frames;
    s32 strength;

    port = ScriptReadU8();
    motor = ScriptReadU8();
    frames = ScriptReadU8();
    strength = ScriptReadU8();
    if (port & SCRIPT_REG) {
        frames = ctx->regs[frames];
        strength = ctx->regs[strength];
    }
    if (motor != 0) {
        PadRumbleBig(port & 0x7F, frames, strength);
    } else {
        PadRumbleSmall(port & 0x7F, frames, strength);
    }
    return 1;
}

s32 ScriptOpGetTextCharFrame(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->regs[index] = TextCharFrame(ctx->regs[index]);
    return 1;
}

// Runs the script of `ctx` until a handler returns 0, unless it still has
// frames to wait.
void ScriptThreadRun(ScriptCtx* ctx) {
    if (ctx->waitFrames > 0 && --ctx->waitFrames > 0) {
        return;
    }
    g_ScriptPc = ctx->pc;
    if (g_ScriptPc == NULL) {
        return;
    }
    do {
        if (*g_ScriptPc >= 0xBC) {
            ctx->pc = NULL;
            g_ErrorCount++;
            return;
        }
    } while (s_ScriptOpcodes[*g_ScriptPc++].handler(ctx) && g_ScriptPc != NULL);
    ctx->pc = g_ScriptPc;
}
