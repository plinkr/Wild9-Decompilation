// SPDX-License-Identifier: AGPL-3.0-or-later
// The ride module (RideHudDraw to RideDispatch): see ride.h.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "gte.h"
#include "tiles.h"
#include "camera.h"
#include "anim.h"
#include "heap.h"
#include "rng.h"
#include "sprite.h"
#include "sprite_table.h"
#include "particle.h"
#include "actor.h"
#include "entity_event.h"
#include "entity_point.h"
#include "script_native.h"
#include "script.h"
#include "ride.h"
#include "sound.h"
#include "hud.h"

Entity** g_FreefallPickups;
Entity* g_RidePlayerMirror;
s32 g_FreefallAmbientSegment;
s32 g_FreefallTouching;
Entity* g_FreefallEnemy;
s32 g_RideTurnSoundPlayed;
s32 g_FreefallPickupTimer;
s32 g_RideEnemyBoostTimer;
s32 g_FreefallAmbientVolume;
s32 g_RideEnemyHeading;
s32 g_RideEnemyScale;
s32 g_RideEnemyAttackCounter;
s32 g_FreefallRecordIndex;
s32 g_RideEnemySpeed;
s32 g_RideGruntCount;
s32 D_800777C8;
s32 g_RideJumpHeight;
s32 g_RideKnockSteer;
s32 g_FreefallPlayerHealthRiseTimer;
s32 g_RideHomingShotCount;
s32 g_FreefallSegmentAhead;
s32 g_RideHeading;
s32 g_FreefallAmbientVoice;
s32* g_FreefallSegmentOffsets;
s32 g_RideSpeed;
s32 g_RideShakeTimer;
FreefallSegment** g_FreefallSegments;
s32 g_RideFrameCount;
s32 g_FreefallEndingCountdown;
s16* g_RideObstacleVisibility;
FreefallSegment* g_FreefallEndingSegment;
s32 g_FreefallFrameCount;
s32 g_RideWindVoice;
s32 g_FreefallEnemyAttackTimer;
s32 g_RideEnemySteer;
s32 g_FreefallAmbientSound;
s32 g_FreefallScriptBase;
s32 g_RideContactCooldown;
s32 g_RideEnemyYaw;
s32 g_RideMaxSpeed;
s32 g_RidePickupKind;
s32 g_FreefallTrackFilling;
s32 g_FreefallPlayerEasedHealth;
s32 g_RideEnemyVoice;
s32 g_RideLastAction;
Entity* g_RideEnemy;
s32 g_RideLastObstacle;
s32 g_FreefallEnemyHealthRiseTimer;
s32 D_8007791C;
s16* g_RideObstacleEdges;
s32 g_RideRestartTimer;
Entity* g_RideEnemyMirror;
VECTOR* g_RideObstacleViewPositions;
s32 g_FreefallTrackState;
s32 g_FreefallEnemyDodging;
s32 g_RideControlLockTimer;
s32 g_RideJumpPhase;
s32* g_FreefallSegmentLists;
s32 g_RideJumpAmplitude;
s32 g_RidePickupTimer;
s32 g_RideEnemyAvoiding;
s32 g_RideEnemyJumpHeight;
s32 g_RideEnemyHits;
s32 g_RideContactAction;
s32 g_RideTripFrames;
s32 g_FreefallShakeTimer;
s32 g_RideEnemyVolume;
s32 g_FreefallEnemyEasedHealth;
s32 g_FreefallEnding;
s32 g_RideLandSoundPlayed;
Entity* g_FreefallPlayer;
s32 g_RideSmallMotorTimer;
s32 g_RideBigMotorTimer;
s32 g_RideSmallMotorLevel;
s32 g_RideBigMotorLevel;
s16* g_FreefallPickupOffsets;
s32 g_RideMissileMissed;
s16* g_RideObstacleKinds;
s32 g_RideEnemyBurnTimer;
s32 D_80077A28;
s32 g_FreefallClearSegments;
s32 g_RideLeftDamage;
s32 g_FreefallListIndex;
RideConfig* g_RideConfig;
Entity* g_RidePickup;
s32 g_FreefallShakeX;
s32 g_FreefallShakeY;
s32 g_RideEnemyInRangeTimer;
s32 g_RideCrashTimer;
s32 g_FreefallEnemiesLeft;
s32 g_RideHeadingCos;
s32 g_RideHeadingSin;
s16* g_RideObstacleYaws;
s32* g_RideGrid;
s32 g_FreefallEnemyLungeVoice;
s16 g_RideSunDirection[3];
s32 g_RideIceScrapeVoice;
s16 g_FreefallPrevPosition[3];
s32 g_FreefallContactRumble;
s32 g_RideEnemyDamageFxTimer;
s16* g_FreefallSegmentParts;
s32 g_FreefallPushTimer;
VECTOR* g_RideObstaclePositions;
s32 g_FreefallEndingIndex;
s32 g_FreefallGrabTimer;
s32 g_RideObstacleCursor;
s32 g_FreefallHold;
s32 g_RideEnemyJumpPhase;
s16 g_FreefallEnemyWanderTarget[3];
s32 g_RideEnemySwerveTimer;
s32 g_FreefallRecycleIndex;
s16* g_RideObstacleFall;
u16* g_RideObstacleFallYaws;
s32 g_RideEnemyJumpAmplitude;
s32 g_RideBurnTimer;
s32 g_RideSteer;
s32 g_RideRightDamage;
s32 g_RideEnemySwerveSide;
s32* g_FreefallSegmentList;
s32 g_RideBurnVoice;
s32 g_RideCrashCount;
s32 g_RideYellPlayed;
s32 g_RideEnemyOutOfRangeTimer;
s32 g_FreefallEndingApproach;
s32 g_RideYaw;
s32 g_RideFireHeld;
s32 g_RideExitOffsetZ;
s32 g_RideWreckTimer;
s32 g_RideBobPhase;
s32 g_RideBikeVoice;
Entity* g_RidePlayer;
s32 g_FreefallBubbleTimer;
Entity* g_RideHelpActor;
s16 g_RideViewOrigin[3];
s32 g_FreefallEnemyDigits[3];
RideConfig g_FreefallConfigLevel5;
RideConfig g_FreefallConfigLevel11;
s32 g_RideEnemyPosition[3];
s32 g_RideCrashViewPosition[3];
RideMissile g_RideMissiles[2];
s32 g_RidePosition[3];
HudGauge g_RideEnemyGauge;
Particle* g_RideObstacleShadows[35];
MATRIX g_RideViewMatrix;
Particle* g_RideStars[5];
FreefallBody g_FreefallPlayerBody;
s32 g_RideStarTimers[5];
s32 g_FreefallPositionDelta[3];
Particle* g_RideLensFlare[6];
s32 g_RideLivesDigits[3];
s32 g_RideEnemyPrevViewPosition[3];
s32 g_RidePickupPosition[3];
s32 g_RideFinishPosition[3];
s32 g_RideCrashPosition[3];
HudGauge g_RidePlayerGauge;
FreefallBody g_FreefallEnemyBody;
s32 g_FreefallHoldOffset[3];

// The clip tables give the clip to play next, by the current clip (row) and the
// action (column). They are flat: as [][8] the lookups lose two instructions.
static s16 s_FreefallPlayerClips[] = {
    // clang-format off
    0, 13, 10, 1, 4, 7, 0, 0, // 0
    3, 3, 3, 2, 3, 3, 0, 0, // 1
    3, 3, 3, 2, 3, 3, 0, 0, // 2
    0, 13, 10, 1, 4, 7, 0, 0, // 3
    6, 6, 6, 6, 5, 6, 0, 0, // 4
    6, 6, 6, 6, 5, 6, 0, 0, // 5
    0, 13, 10, 1, 4, 7, 0, 0, // 6
    9, 9, 9, 9, 9, 8, 0, 0, // 7
    9, 9, 9, 9, 9, 8, 0, 0, // 8
    0, 13, 10, 1, 4, 7, 0, 0, // 9
    12, 12, 11, 12, 12, 12, 0, 0, // 10
    12, 12, 11, 12, 12, 12, 0, 0, // 11
    0, 13, 10, 1, 4, 7, 0, 0, // 12
    15, 14, 15, 15, 15, 15, 0, 0, // 13
    15, 14, 15, 15, 15, 15, 0, 0, // 14
    0, 13, 10, 1, 4, 7, 0, 0, // 15
    18, 18, 18, 18, 18, 18, 0, 0, // 16
    16, 16, 16, 16, 16, 16, 0, 0, // 17
    0, 0, 0, 0, 0, 0, 0, 0, // 18
    9, 19, 19, 19, 19, 19, 0, 0, // 19
    11, 11, 11, 11, 11, 11, 0, 0, // 20
    14, 14, 14, 14, 14, 14, 0, 0, // 21
    23, 23, 23, 23, 23, 0, 0, 0, // 22
    23, 23, 23, 23, 23, 0, 0, 0, // 23
    0, 0, 0, 0, 0, 0, 0, 0, // 24
    26, 26, 26, 26, 26, 0, 0, 0, // 25
    26, 26, 26, 26, 26, 0, 0, 0, // 26
    0, 0, 0, 0, 0, 0, 0, 0, // 27
    34, 34, 34, 34, 34, 0, 0, 0, // 28
    29, 29, 29, 29, 29, 0, 0, 0, // 29
    0, 0, 0, 0, 0, 0, 0, 0, // 30
    35, 35, 35, 35, 35, 0, 0, 0, // 31
    32, 32, 32, 32, 32, 0, 0, 0, // 32
    0, 0, 0, 0, 0, 0, 0, 0, // 33
    34, 34, 34, 34, 34, 0, 0, 0, // 34
    35, 35, 35, 35, 35, 0, 0, 0, // 35
    36, 36, 36, 36, 36, 0, 0, 0, // 36
    37, 37, 37, 37, 37, 0, 0, 0, // 37
    38, 38, 38, 38, 38, 0, 0, 0, // 38
    39, 39, 39, 39, 39, 0, 0, 0, // 39
    41, 41, 41, 41, 41, 0, 0, 0, // 40
    41, 41, 41, 41, 41, 0, 0, 0, // 41
    // clang-format on
};

static s16 s_FreefallEnemyClips[] = {
    // clang-format off
    0, 6, 3, 12, 9, 0, 0, 0, // 0
    2, 2, 2, 2, 2, 0, 0, 0, // 1
    2, 2, 2, 2, 2, 0, 0, 0, // 2
    5, 5, 4, 12, 9, 0, 0, 0, // 3
    5, 5, 4, 12, 9, 0, 0, 0, // 4
    0, 6, 3, 12, 9, 0, 0, 0, // 5
    8, 7, 8, 12, 9, 0, 0, 0, // 6
    8, 7, 8, 12, 9, 0, 0, 0, // 7
    0, 6, 3, 12, 9, 0, 0, 0, // 8
    11, 11, 11, 11, 10, 0, 0, 0, // 9
    11, 11, 11, 11, 10, 0, 0, 0, // 10
    0, 6, 3, 12, 9, 0, 0, 0, // 11
    14, 14, 14, 13, 14, 0, 0, 0, // 12
    14, 14, 14, 13, 14, 0, 0, 0, // 13
    0, 6, 3, 12, 9, 0, 0, 0, // 14
    16, 16, 16, 16, 16, 0, 0, 0, // 15
    16, 16, 16, 16, 16, 0, 0, 0, // 16
    0, 0, 0, 0, 0, 0, 0, 0, // 17
    19, 19, 19, 19, 19, 0, 0, 0, // 18
    19, 19, 19, 19, 19, 0, 0, 0, // 19
    0, 0, 0, 0, 0, 0, 0, 0, // 20
    21, 21, 21, 21, 21, 0, 0, 0, // 21
    23, 23, 23, 23, 23, 0, 0, 0, // 22
    23, 23, 23, 23, 23, 0, 0, 0, // 23
    0, 0, 0, 0, 0, 0, 0, 0, // 24
    26, 26, 26, 26, 26, 0, 0, 0, // 25
    26, 26, 26, 26, 26, 0, 0, 0, // 26
    0, 0, 0, 0, 0, 0, 0, 0, // 27
    // clang-format on
};

static s16 s_RideBikeClips[] = {
    // clang-format off
    0, 9, 3, 1, 6, 5, 0, 0, // 0
    0, 9, 3, 1, 6, 5, 0, 0, // 1
    4, 4, 2, 1, 6, 5, 0, 0, // 2
    4, 4, 2, 1, 6, 5, 0, 0, // 3
    0, 9, 3, 1, 6, 5, 0, 0, // 4
    0, 9, 3, 1, 6, 5, 0, 0, // 5
    0, 9, 3, 1, 6, 5, 0, 0, // 6
    7, 7, 7, 7, 7, 7, 0, 0, // 7
    10, 8, 10, 1, 6, 5, 0, 0, // 8
    10, 8, 10, 1, 6, 5, 0, 0, // 9
    0, 0, 3, 1, 6, 5, 0, 0, // 10
    12, 12, 12, 12, 12, 12, 0, 0, // 11
    12, 12, 12, 12, 12, 12, 0, 0, // 12
    // clang-format on
};

static s16 s_RideBeastClips[] = {
    // clang-format off
    0, 0, 0, 4, 0, 0, 2, 0, // 0
    0, 0, 0, 4, 0, 0, 0, 0, // 1
    1, 3, 3, 9, 3, 3, 3, 0, // 2
    1, 3, 3, 9, 3, 3, 3, 0, // 3
    5, 5, 5, 5, 5, 5, 5, 0, // 4
    6, 5, 5, 5, 5, 5, 6, 0, // 5
    7, 7, 7, 7, 7, 7, 7, 0, // 6
    8, 7, 7, 7, 7, 7, 8, 0, // 7
    0, 0, 0, 0, 0, 0, 0, 0, // 8
    10, 10, 10, 10, 10, 10, 10, 0, // 9
    11, 10, 10, 10, 10, 10, 11, 0, // 10
    12, 12, 12, 12, 12, 12, 12, 0, // 11
    13, 12, 12, 12, 12, 12, 13, 0, // 12
    3, 3, 3, 3, 3, 3, 3, 0, // 13
    15, 15, 15, 15, 15, 15, 15, 0, // 14
    14, 14, 14, 14, 14, 14, 14, 0, // 15
    3, 3, 3, 3, 3, 3, 3, 0, // 16
    18, 18, 18, 18, 18, 18, 18, 0, // 17
    19, 18, 18, 18, 18, 18, 18, 0, // 18
    0, 0, 0, 0, 0, 0, 0, 0, // 19
    3, 3, 3, 3, 3, 3, 3, 0, // 20
    3, 3, 3, 3, 3, 3, 3, 0, // 21
    23, 23, 23, 23, 23, 23, 23, 0, // 22
    23, 23, 23, 23, 23, 23, 23, 0, // 23
    // clang-format on
};

static u16 s_RideEnemyClips[] = {
    // clang-format off
    0, 1, 4, 14, 0, 0, 0, 0, // 0
    3, 2, 3, 3, 0, 0, 0, 0, // 1
    3, 2, 3, 3, 0, 0, 0, 0, // 2
    0, 1, 4, 14, 0, 0, 0, 0, // 3
    6, 6, 5, 6, 0, 0, 0, 0, // 4
    6, 6, 5, 6, 0, 0, 0, 0, // 5
    0, 1, 4, 14, 0, 0, 0, 0, // 6
    8, 9, 9, 9, 0, 0, 0, 0, // 7
    9, 9, 9, 9, 0, 0, 0, 0, // 8
    0, 1, 4, 14, 0, 0, 0, 0, // 9
    11, 12, 12, 12, 0, 0, 0, 0, // 10
    12, 12, 12, 12, 0, 0, 0, 0, // 11
    0, 1, 4, 14, 0, 0, 0, 0, // 12
    13, 13, 13, 13, 0, 0, 0, 0, // 13
    0, 0, 0, 14, 0, 0, 0, 0, // 14
    0, 0, 0, 0, 0, 0, 0, 0, // 15
    16, 16, 16, 16, 0, 0, 0, 0, // 16
    // clang-format on
};

static RideConfig s_RideConfigLevel3 = {
    0, // bgR
    {0},
    0, // bgG
    {0},
    0, // bgB
    {0},
    -4,                                     // bgOriginY
    1,                                      // hasStars
    1,                                      // hasMissiles
    0,                                      // hasObstacleLod
    -68,                                    // viewDepthOffset
    0,                                      // hasLensFlare
    70,                                     // obstacleCount
    80,                                     // baseSpeed
    250,                                    // maxSpeed
    200,                                    // maxSpeedEasy
    0,                                      // playerOffsetY
    0,                                      // playerPitch
    0,                                      // hasPlayerMirror
    0,                                      // isBeast
    2048,                                   // enemyNearDist
    5,                                      // enemyHits
    0,                                      // hasEnemyMirror
    1,                                      // exhaustCount
    10,                                     // exhaustR
    10,                                     // exhaustG
    100,                                    // exhaustB
    {{0, -32, -352}, {0, 0, 0}, {0, 0, 0}}, // exhaustOffsets
    640,                                    // enemyViewMargin
    s_RideBikeClips,                        // playerClips
    s_RideEnemyClips,                       // enemyClips
    0,                                      // hasParticles
    0,                                      // particleSlot
    0,                                      // particleScale
    0,                                      // particleR
    0,                                      // particleG
    0,                                      // particleB
    0,                                      // particleCount
    0,                                      // fillMaskX
    0,                                      // fillOffsetX
    0,                                      // fillMaskY
    0,                                      // fillOffsetY
    0,                                      // fillMaskZ
    0,                                      // fillOffsetZ
    0,                                      // spawnMaskX
    0,                                      // spawnOffsetX
    0,                                      // spawnMaskY
    0,                                      // spawnOffsetY
    0,                                      // spawnMaskZ
    0,                                      // spawnOffsetZ
    0,                                      // spawnAddSpeed
    0,                                      // particleStepX
    0,                                      // particleStepY
    0,                                      // particleStepZ
    0,                                      // particleFloorY
};

static RideConfig s_RideConfigLevel6 = {
    0, // bgR
    {0},
    0, // bgG
    {0},
    0, // bgB
    {0},
    15,                                         // bgOriginY
    1,                                          // hasStars
    1,                                          // hasMissiles
    1,                                          // hasObstacleLod
    0,                                          // viewDepthOffset
    1,                                          // hasLensFlare
    90,                                         // obstacleCount
    80,                                         // baseSpeed
    250,                                        // maxSpeed
    200,                                        // maxSpeedEasy
    0,                                          // playerOffsetY
    0,                                          // playerPitch
    1,                                          // hasPlayerMirror
    0,                                          // isBeast
    2048,                                       // enemyNearDist
    5,                                          // enemyHits
    1,                                          // hasEnemyMirror
    2,                                          // exhaustCount
    10,                                         // exhaustR
    100,                                        // exhaustG
    10,                                         // exhaustB
    {{-83, 0, -317}, {83, 0, -317}, {0, 0, 0}}, // exhaustOffsets
    640,                                        // enemyViewMargin
    s_RideBikeClips,                            // playerClips
    s_RideEnemyClips,                           // enemyClips
    1,                                          // hasParticles
    SHEET_GLOW,                                 // particleSlot
    10,                                         // particleScale
    64,                                         // particleR
    64,                                         // particleG
    64,                                         // particleB
    1,                                          // particleCount
    4095,                                       // fillMaskX
    -2048,                                      // fillOffsetX
    2047,                                       // fillMaskY
    -1500,                                      // fillOffsetY
    4095,                                       // fillMaskZ
    512,                                        // fillOffsetZ
    4095,                                       // spawnMaskX
    -2048,                                      // spawnOffsetX
    0,                                          // spawnMaskY
    -1500,                                      // spawnOffsetY
    4095,                                       // spawnMaskZ
    512,                                        // spawnOffsetZ
    1,                                          // spawnAddSpeed
    0,                                          // particleStepX
    250,                                        // particleStepY
    0,                                          // particleStepZ
    200,                                        // particleFloorY
};

static RideConfig s_RideConfigLevel9 = {
    172, // bgR
    {0},
    155, // bgG
    {0},
    122, // bgB
    {0},
    15,                                // bgOriginY
    0,                                 // hasStars
    0,                                 // hasMissiles
    0,                                 // hasObstacleLod
    -1200,                             // viewDepthOffset
    1,                                 // hasLensFlare
    200,                               // obstacleCount
    50,                                // baseSpeed
    150,                               // maxSpeed
    130,                               // maxSpeedEasy
    100,                               // playerOffsetY
    150,                               // playerPitch
    1,                                 // hasPlayerMirror
    1,                                 // isBeast
    128,                               // enemyNearDist
    5,                                 // enemyHits
    0,                                 // hasEnemyMirror
    0,                                 // exhaustCount
    0,                                 // exhaustR
    0,                                 // exhaustG
    0,                                 // exhaustB
    {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, // exhaustOffsets
    1500,                              // enemyViewMargin
    s_RideBeastClips,                  // playerClips
    s_RideEnemyClips,                  // enemyClips
    0,                                 // hasParticles
    0,                                 // particleSlot
    0,                                 // particleScale
    0,                                 // particleR
    0,                                 // particleG
    0,                                 // particleB
    0,                                 // particleCount
    0,                                 // fillMaskX
    0,                                 // fillOffsetX
    0,                                 // fillMaskY
    0,                                 // fillOffsetY
    0,                                 // fillMaskZ
    0,                                 // fillOffsetZ
    0,                                 // spawnMaskX
    0,                                 // spawnOffsetX
    0,                                 // spawnMaskY
    0,                                 // spawnOffsetY
    0,                                 // spawnMaskZ
    0,                                 // spawnOffsetZ
    0,                                 // spawnAddSpeed
    0,                                 // particleStepX
    0,                                 // particleStepY
    0,                                 // particleStepZ
    0,                                 // particleFloorY
};

static RideConfig s_RideConfigLevel13 = {
    189, // bgR
    {0},
    154, // bgG
    {0},
    217, // bgB
    {0},
    5,                                                 // bgOriginY
    0,                                                 // hasStars
    1,                                                 // hasMissiles
    0,                                                 // hasObstacleLod
    0,                                                 // viewDepthOffset
    0,                                                 // hasLensFlare
    40,                                                // obstacleCount
    200,                                               // baseSpeed
    550,                                               // maxSpeed
    450,                                               // maxSpeedEasy
    0,                                                 // playerOffsetY
    0,                                                 // playerPitch
    1,                                                 // hasPlayerMirror
    0,                                                 // isBeast
    3048,                                              // enemyNearDist
    5,                                                 // enemyHits
    1,                                                 // hasEnemyMirror
    2,                                                 // exhaustCount
    100,                                               // exhaustR
    10,                                                // exhaustG
    10,                                                // exhaustB
    {{-80, 33, -352}, {80, 33, -352}, {0, 119, -352}}, // exhaustOffsets
    640,                                               // enemyViewMargin
    s_RideBikeClips,                                   // playerClips
    s_RideEnemyClips,                                  // enemyClips
    1,                                                 // hasParticles
    SHEET_GLOW,                                        // particleSlot
    10,                                                // particleScale
    64,                                                // particleR
    64,                                                // particleG
    64,                                                // particleB
    1,                                                 // particleCount
    4095,                                              // fillMaskX
    -2048,                                             // fillOffsetX
    2047,                                              // fillMaskY
    -1500,                                             // fillOffsetY
    4095,                                              // fillMaskZ
    512,                                               // fillOffsetZ
    4095,                                              // spawnMaskX
    -2048,                                             // spawnOffsetX
    0,                                                 // spawnMaskY
    -1500,                                             // spawnOffsetY
    4095,                                              // spawnMaskZ
    512,                                               // spawnOffsetZ
    1,                                                 // spawnAddSpeed
    0,                                                 // particleStepX
    20,                                                // particleStepY
    0,                                                 // particleStepZ
    300,                                               // particleFloorY
};

static s16 s_FreefallObstacleClasses[] = {
    ACTOR_CLASS_DBLOCK1,   ACTOR_CLASS_BARRIER,  ACTOR_CLASS_PLANKS,
    ACTOR_CLASS_ZFAN,      ACTOR_CLASS_BOULDERA, ACTOR_CLASS_PROPA,
    ACTOR_CLASS_GATEA,     ACTOR_CLASS_MANGLER,  ACTOR_CLASS_DECAP,
    ACTOR_CLASS_BEAMBOX,   ACTOR_CLASS_BOAT,     ACTOR_CLASS_NITRO,
    ACTOR_CLASS_PROP_PLAT, ACTOR_CLASS_PROP_FAN, ACTOR_CLASS_GRUNTA,
    ACTOR_CLASS_GRUNTB,
};

// The free fall tube is a ring of segments, recycled as Wex passes them.
#define FREEFALL_SEGMENT_COUNT 15
#define FREEFALL_SEGMENT_LENGTH 1344

// Runs a pad motor at `level` for `frames` frames unless it runs harder
// already (RideMotorsUpdate and FreefallMotorsUpdate feed the motors).
#define RIDE_SMALL_MOTOR(level, frames)                                        \
    if (g_RideSmallMotorLevel <= (level)) {                                    \
        g_RideSmallMotorLevel = (level);                                       \
        g_RideSmallMotorTimer = (frames);                                      \
    }
#define RIDE_BIG_MOTOR(level, frames)                                          \
    if (g_RideBigMotorLevel <= (level)) {                                      \
        g_RideBigMotorLevel = (level);                                         \
        g_RideBigMotorTimer = (frames);                                        \
    }

// After a life is lost: closes the iris and starts the countdown to the
// restart, or with no life left goes to the continue screen.
#define RIDE_RESTART_OR_FAIL()                                                 \
    if (g_ScriptGlobals.vars.lives == 0) {                                     \
        g_ScriptGlobals.vars.levelEnd = 1;                                     \
        g_ScriptGlobals.vars.levelResult = LEVEL_RESULT_CONTINUE;              \
    } else {                                                                   \
        g_ScriptGlobals.vars.irisRequest = IRIS_CLOSE;                         \
        g_RideRestartTimer = 1;                                                \
    }

// How long the free fall enemy holds off before it attacks, in frames.
#define FREEFALL_ENEMY_ATTACK_DELAY                                            \
    (g_ScriptGlobals.vars.difficulty == DIFFICULTY_EASY ? 128 : 64)

void RideHudDraw(void) {
    if (g_RideConfig == &g_FreefallConfigLevel5 ||
        g_RideConfig == &g_FreefallConfigLevel11) {
        if (g_RideConfig == &g_FreefallConfigLevel5) {
            HudEnemyGaugeDraw(
                0, g_FreefallEnemiesLeft < 1 ? HUD_PANEL_OUT : HUD_PANEL_IN,
                g_FreefallEnemyDigits, &g_RideEnemyGauge,
                g_FreefallEnemyHealthRiseTimer > 0);
        } else {
            HudEnemyGaugeDraw(
                0,
                g_FreefallEnemiesLeft <= 0
                    ? HUD_PANEL_DIGITS_RIGHT | HUD_PANEL_OUT
                    : HUD_PANEL_DIGITS_RIGHT | HUD_PANEL_IN,
                g_FreefallEnemyDigits, &g_RideEnemyGauge,
                g_FreefallEnemyHealthRiseTimer > 0);
        }
        HudPlayerGaugeDraw(0, g_RideLivesDigits, &g_RidePlayerGauge,
                           g_FreefallPlayerHealthRiseTimer > 0);
    } else {
        HudEnemyGaugeDraw(0,
                          g_RideEnemyInRangeTimer < 16 || g_RideEnemyHits <= 0
                              ? HUD_PANEL_OUT
                              : HUD_PANEL_IN,
                          NULL, &g_RideEnemyGauge, 0);
        HudPlayerGaugeDraw(0, g_RideLivesDigits, &g_RidePlayerGauge, 0);
    }
}

void EntityPartsHideAll(Entity* ent) {
    Entity* child;

    for (child = ent->parts; child != NULL; child = child->next) {
        child->flagsKind.half[0] |= PART_HIDE | PART_NOT_DRAWN;
    }
}

void EntityPartsShowAll(Entity* ent) {
    Entity* child;

    for (child = ent->parts; child != NULL; child = child->next) {
        child->flagsKind.half[0] &= ~(PART_HIDE | PART_NOT_DRAWN);
    }
}

// Shows part `showIndex` and hides part `hideIndex`; a negative index is none.
void EntityPartSwap(Entity* ent, s32 showIndex, s32 hideIndex) {
    Entity* child;

    for (child = ent->parts;
         (showIndex >= 0 || hideIndex >= 0) && child != NULL;
         child = child->next) {
        if (--hideIndex == -1) {
            child->flagsKind.half[0] |= PART_HIDE | PART_NOT_DRAWN;
        }
        if (--showIndex == -1) {
            child->flagsKind.half[0] &= ~(PART_HIDE | PART_NOT_DRAWN);
        }
    }
}

// RideWorldWrap keeps g_RidePosition within 0 to 0x7FFF: when it leaves, the
// whole world moves by 0x8000. A missile at 0 is taken as unused.
void RideWorldShiftX(s32 delta) {
    s32 i;

    g_RidePosition[0] += delta;
    g_RideEnemyPosition[0] += delta;
    g_RideCrashPosition[0] += delta;
    g_RideFinishPosition[0] += delta;
    g_RidePickupPosition[0] += delta;
    for (i = 0; i < 2; i++) {
        if (g_RideMissiles[i].x != 0) {
            g_RideMissiles[i].x += delta;
        }
    }
    for (i = 0; i < g_RideConfig->obstacleCount; i++) {
        g_RideObstaclePositions[i].vx += delta;
    }
}

void RideWorldShiftZ(s32 delta) {
    s32 i;

    g_RidePosition[2] += delta;
    g_RideEnemyPosition[2] += delta;
    g_RideCrashPosition[2] += delta;
    g_RideFinishPosition[2] += delta;
    g_RidePickupPosition[2] += delta;
    for (i = 0; i < 2; i++) {
        if (g_RideMissiles[i].z != 0) {
            g_RideMissiles[i].z += delta;
        }
    }
    for (i = 0; i < g_RideConfig->obstacleCount; i++) {
        g_RideObstaclePositions[i].vz += delta;
    }
}

// The direction of the sun and the scales of its sprite and its flare's.
void RideLensFlareReset(void) {
    g_RideSunDirection[0] = 0x4000;
    g_RideSunDirection[1] = -0xD48;
    g_RideSunDirection[2] = 0;
    if (g_RideConfig == &s_RideConfigLevel9) {
        g_RideLensFlare[0]->sprite->scale = 2560;
    } else {
        g_RideLensFlare[0]->sprite->scale = 102;
    }
    g_RideLensFlare[1]->sprite->scale = 2560;
    g_RideLensFlare[2]->sprite->scale = 768;
    g_RideLensFlare[3]->sprite->scale = 180;
    g_RideLensFlare[4]->sprite->scale = 110;
    g_RideLensFlare[5]->sprite->scale = 60;
}

// The sun and its flare, on the line from g_RideSunDirection through the
// middle of the view and a little past it, brighter the smaller its x.
void RideLensFlareUpdate(void) {
    SVECTOR dir;
    VECTOR pos;
    VECTOR step;
    s32 dist;
    s32 shade;
    s32 r;
    s32 g;
    s32 b;
    s32 i;

    dir.vx = g_RideSunDirection[0];
    dir.vy = g_RideSunDirection[1];
    dir.vz = g_RideSunDirection[2];
    gte_ldv0(&dir);
    gte_rtv0tr();
    gte_stlvl(&pos);
    step.vx = pos.vx >> 1;
    step.vy = pos.vy >> 1;
    dist = ABS(pos.vx);
    if (dist < 8192 && pos.vz > 0) {
        shade = 127 - (dist >> 6);
        if (g_RideConfig == &s_RideConfigLevel6) {
            shade >>= 1;
        }
    } else {
        shade = 0;
    }
    for (i = 0; i < 6; i++) {
        g_RideLensFlare[i]->x = FIXED(pos.vx);
        g_RideLensFlare[i]->y = FIXED(pos.vy);
        g_RideLensFlare[i]->z = FIXED(pos.vz);
        switch (i) {
        case 1:
            r = shade * 2;
            g = shade * 2;
            b = shade * 2;
            break;
        case 2:
            r = shade;
            g = shade >> 1;
            b = shade >> 1;
            break;
        case 3:
            r = shade >> 2;
            g = shade >> 1;
            b = shade >> 2;
            break;
        case 4:
            r = shade >> 2;
            g = shade >> 2;
            b = shade >> 1;
            break;
        default:
            if (g_RideConfig == &s_RideConfigLevel9 && i == 0) {
                r = 255;
                g = 255;
                b = 255;
            } else {
                r = shade >> 1;
                g = shade >> 1;
                b = shade >> 1;
            }
            break;
        }
        g_RideLensFlare[i]->color.c.r = r;
        g_RideLensFlare[i]->color.c.g = g;
        g_RideLensFlare[i]->color.c.b = b;
        if (i != 1) {
            pos.vx -= step.vx;
            pos.vy -= step.vy;
        }
        if (i == 2) {
            pos.vz -= 0x3426;
            step.vx >>= 3;
            step.vy >>= 3;
        }
    }
}

void RideLensFlareCreate(void) {
    s32 vel[3];
    s32 pos[3];
    s32 i;

    pos[0] = 0x4000;
    pos[1] = 0;
    pos[2] = 0;
    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    for (i = 0; i < 6; i++) {
        //! @bug ParticleSpawn can return NULL (no node granted or no sheet); it
        //! is used unchecked.
        if (g_RideConfig == &s_RideConfigLevel9) {
            g_RideLensFlare[i] =
                ParticleSpawn(i < 2 ? RIDE_SHEET_FLARE_A : RIDE_SHEET_FLARE_B,
                              pos, vel, PARTICLE_NO_LIFE);
        } else {
            g_RideLensFlare[i] =
                ParticleSpawn(i == 1 ? RIDE_SHEET_FLARE_A : RIDE_SHEET_FLARE_B,
                              pos, vel, PARTICLE_NO_LIFE);
        }
        g_RideLensFlare[i]->sprite->frameStep = 0;
        if (g_RideConfig == &s_RideConfigLevel9 && i == 0) {
            g_RideLensFlare[0]->sprite->framePos = 0x100;
        } else {
            g_RideLensFlare[i]->sprite->framePos = 0;
        }
    }
    RideLensFlareUpdate();
}

void RideStarsReset(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        g_RideStarTimers[i] = -(RngNext() & 0x20);
    }
}

void RideStarsCreate(void) {
    s32 vel[3];
    s32 pos[3];
    s32 i;

    pos[0] = 0;
    pos[1] = 0;
    pos[2] = 0x4000;
    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    for (i = 0; i < 5; i++) {
        //! @bug ParticleSpawn can return NULL (no node granted or no sheet); it
        //! is used unchecked.
        g_RideStars[i] =
            ParticleSpawn(RIDE_SHEET_STAR, pos, vel, PARTICLE_NO_LIFE);
        g_RideStars[i]->color.c.r = 0;
        g_RideStars[i]->color.c.g = 0;
        g_RideStars[i]->color.c.b = 0;
    }
}

// Five stars: each waits a random time, brightens and fades in 16 frames in
// the upper half of the view (in level 3, in either half), and waits again.
void RideStarsUpdate(void) {
    s32 y;
    s32 shade;
    s32 i;

    for (i = 0; i < 5; i++) {
        if (g_RideStarTimers[i] >= 0) {
            if (g_RideStarTimers[i] == 0) {
                g_RideStars[i]->x = FIXED((RngNext() & 0x1FFF) - 0x1000);
                if (g_RideConfig != &s_RideConfigLevel3 || (RngNext() & 1)) {
                    y = -(RngNext() & 0x7FF) - 0x300;
                } else {
                    y = (RngNext() & 0x7FF) + 0x300;
                }
                g_RideStars[i]->y = FIXED(y);
                g_RideStars[i]->sprite->scale = RngNext() & 0x7F;
            } else {
                g_RideStars[i]->x += FIXED(g_RideSteer >> 1);
                if (g_RideStarTimers[i] < 9) {
                    shade = g_RideStarTimers[i] * 32 - 1;
                } else if (g_RideStarTimers[i] < 16) {
                    shade = 512 - g_RideStarTimers[i] * 32;
                } else {
                    g_RideStarTimers[i] = -(RngNext() & 0x3F);
                    shade = 0;
                }
                g_RideStars[i]->color.c.r = shade;
                g_RideStars[i]->color.c.g = shade;
                g_RideStars[i]->color.c.b = shade;
            }
        }
        g_RideStarTimers[i]++;
    }
}

void RideWeaponsReset(void) {
    s32 i;
    s32 j;

    g_ScriptGlobals.vars.missileAmmo = 2;
    g_ScriptGlobals.vars.homingAmmo = 0;
    g_RidePickupTimer = 10;
    g_RidePickupKind = RIDE_PICKUP_NONE;
    g_RidePickupPosition[0] = 0;
    g_RidePickup = NULL;
    g_RidePickupPosition[1] = 0;
    g_RidePickupPosition[2] = 0;
    for (i = 0; i < 2; i++) {
        g_RideMissiles[i].state = RIDE_MISSILE_FREE;
        for (j = 0; j < 20; j++) {
            g_RideMissiles[i].trail[j] = NULL;
        }
    }
}

void RideEnemyReset(void) {
    EntityData* data = g_RideEnemy->data;

    data->props.hitPoints = 999;
    data->flags.half[0] |= ENTITY_NO_CULL;
    data->props.flags &= ~PROPS_ON_PATH;
    g_RideEnemyDamageFxTimer = RngRange(16, 64);
    g_RideEnemyHits = g_RideConfig->enemyHits;
    g_RideEnemySteer = (RngNext() & 1) ? 0x200 : -0x200;
    g_RideEnemyAvoiding = 0;
    g_RideEnemyInRangeTimer = 0;
    g_RideEnemyOutOfRangeTimer = 0;
    g_RideEnemyVoice = 0;
    D_800777C8 = 0;
    g_RideEnemyBoostTimer = 0;
    g_RideEnemyJumpAmplitude = 0;
    g_RideEnemyJumpHeight = 0;
    g_RideEnemyJumpPhase = 0;
    g_RideEnemySwerveTimer = -200;
    g_RideMissileMissed = 0;
    g_RideEnemyBurnTimer = 0;
    g_RideEnemyVolume = 0;
    g_RideEnemyAttackCounter = 0;
    g_FreefallEnemyEasedHealth = 0;
    g_RideEnemyHeading = g_RideHeading;
    g_RideEnemyPosition[0] = g_RidePosition[0];
    g_RideEnemyPosition[1] = g_RidePosition[1] - 160;
    g_RideEnemyPosition[2] = g_RidePosition[2] + 0x1000;
    g_RideEnemySpeed = g_RideMaxSpeed * 4;
    memset(&g_RideEnemyGauge, 0, sizeof(g_RideEnemyGauge));
    memset(g_FreefallEnemyDigits, 0, sizeof(g_FreefallEnemyDigits));
    memset(g_RideLivesDigits, 0, sizeof(g_RideLivesDigits));
    memset(&g_RidePlayerGauge, 0, sizeof(g_RidePlayerGauge));
    data->pathState.x = FIXED(g_RideViewOrigin[0]);
    data->pathState.y = FIXED(g_RideViewOrigin[1]);
    g_RideEnemyScale = data->props.axisScale[0];
    data->pathState.z = FIXED(g_RideViewOrigin[2]);
    data->unk160[RIDE_ENEMY_VAR_IS_MIRROR] = 0;
    EntityPartsShowAll(g_RideEnemy);
    if (g_RideConfig == &s_RideConfigLevel3) {
        EntityPartSwap(g_RideEnemy, -1, RIDE_ENEMY_PART_LEVEL3_MIRROR);
    } else if (g_RideConfig == &s_RideConfigLevel6) {
        EntityPartSwap(g_RideEnemy, -1, RIDE_ENEMY_PART_LEVEL6_MIRROR);
    } else if (g_RideConfig == &s_RideConfigLevel13) {
        EntityPartSwap(g_RideEnemy, -1, RIDE_ENEMY_PART_LEVEL13_MIRROR);
    }
    if (g_RideConfig->hasEnemyMirror == 1) {
        data = g_RideEnemyMirror->data;
        data->flags.half[0] |= ENTITY_NO_CULL;
        data->props.flags &= ~(PROPS_COLLIDABLE | PROPS_ON_PATH);
        data->pathState.x = FIXED(g_RideViewOrigin[0]);
        data->pathState.y = FIXED(g_RideViewOrigin[1]);
        data->pathState.z = FIXED(g_RideViewOrigin[2]);
        data->unk160[RIDE_ENEMY_VAR_IS_MIRROR] = 1;
        EntityPartsHideAll(g_RideEnemyMirror);
        if (g_RideConfig == &s_RideConfigLevel6) {
            EntityPartSwap(
                g_RideEnemyMirror, RIDE_ENEMY_PART_LEVEL6_MIRROR, -1);
        } else if (g_RideConfig == &s_RideConfigLevel13) {
            EntityPartSwap(
                g_RideEnemyMirror, RIDE_ENEMY_PART_LEVEL13_MIRROR, -1);
        }
    }
}

// Lays the 35 shadows beside the visible solid obstacles; the ones left over go
// out of sight.
void RideObstacleShadowsUpdate(void) {
    s32 i;
    s32 j;

    j = 0;
    for (i = 0; i < 35; i++) {
        while (j < g_RideConfig->obstacleCount &&
               !(g_RideObstacleVisibility[j] == RIDE_OBSTACLE_VISIBLE &&
                 (g_RideObstacleKinds[j] == RIDE_OBSTACLE_SOLID_A ||
                  g_RideObstacleKinds[j] == RIDE_OBSTACLE_SOLID_B))) {
            j++;
        }
        if (j < g_RideConfig->obstacleCount) {
            g_RideObstacleShadows[i]->x =
                FIXED(g_RideObstacleViewPositions[j].vx) -
                SINE((-g_RideHeading + 0x400) & 0xFFF) * 268;
            g_RideObstacleShadows[i]->y =
                FIXED(g_RideObstacleViewPositions[j].vy - 16);
            g_RideObstacleShadows[i]->z =
                FIXED(g_RideObstacleViewPositions[j].vz) -
                SINE((-g_RideHeading + 0x800) & 0xFFF) * 268;
            g_RideObstacleShadows[i]->sprite->scale = 128;
            g_RideObstacleShadows[i]->rotY = -g_RideHeading + 0x400;
            j++;
        } else {
            g_RideObstacleShadows[i]->x = 0;
            g_RideObstacleShadows[i]->y = -FIXED(10000);
            g_RideObstacleShadows[i]->z = 0;
            g_RideObstacleShadows[i]->sprite->scale = 1;
        }
    }
}

// Scatters the obstacles over the 16 by 16 grid of 0x800 unit cells around the
// player. A g_RideGrid cell equal to g_RideFrameCount is taken this frame; an
// obstacle that finds its cell taken enters later (RideObstaclesUpdate).
void RideObstaclesInit(void) {
    s32* grid;
    s32 i;
    s32 j;
    s32 cell;
    s32 roll;

    g_RideFrameCount = 1;
    grid = g_RideGrid;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            // The cells around the player start taken.
            if (i >= 6 && i < 10 && j >= 6 && j < 10) {
                grid[i * 16 + j] = 1;
            } else {
                grid[i * 16 + j] = 0;
            }
        }
    }

    for (i = 0; i < g_RideConfig->obstacleCount; i++) {
        g_RideObstacleVisibility[i] = RIDE_OBSTACLE_HIDDEN;
        g_RideObstaclePositions[i].vx = RngNext() & 0x7FFF;
        g_RideObstaclePositions[i].vz = RngNext() & 0x7FFF;
        cell = (g_RideObstaclePositions[i].vx >> 11) * 16 +
               (g_RideObstaclePositions[i].vz >> 11);
        if (g_RideGrid[cell] == g_RideFrameCount) {
            g_RideObstacleEdges[i] = (RngNext() & 3) + 1;
            continue;
        }
        g_RideGrid[cell] = g_RideFrameCount;
        g_RideObstacleEdges[i] = 0;
        g_RideObstacleYaws[i] = RngNext() & 0xFFF;
        g_RideObstacleFall[i] = 0;
        if (g_RideConfig == &s_RideConfigLevel9) {
            g_RideObstacleFallYaws[i] = 0;
        }
        g_RideObstacleKinds[i] = RngNext() & 1;
        if ((RngNext() & 0xFFF) >= 0xE75) {
            if (g_RideConfig == &s_RideConfigLevel6 &&
                (RngNext() & 0xFFF) >= 0xE75) {
                g_RideObstacleKinds[i] = RIDE_OBSTACLE_TOWER;
            } else {
                g_RideObstacleKinds[i] += RIDE_OBSTACLE_LOW_A;
                if (g_RideConfig->isBeast == 1 &&
                    g_RideObstacleKinds[i] == RIDE_OBSTACLE_LOW_A) {
                    g_RideObstacleYaws[i] = 0;
                }
            }
        }
        roll = RngNext();
        g_RideObstaclePositions[i].vy = 0;
        g_RideObstaclePositions[i].vx =
            ((g_RideObstaclePositions[i].vx - 0x4000) & ~0x7FF) +
            (roll & 0x3FF);
        roll = RngNext();
        g_RideObstaclePositions[i].vz =
            ((g_RideObstaclePositions[i].vz - 0x4000) & ~0x7FF) +
            (roll & 0x3FF);
    }
}

void RideObstaclesCreate(void) {
    s32 vel[3];
    s32 pos[3];
    s32 i;
    Particle** node;
    Entity* ent;
    EntityData* data;

    g_RideFrameCount = 1;
    //! @bug None of these HeapAllocTop blocks is checked for NULL.
    g_RideObstaclePositions =
        HeapAllocTop(g_RideConfig->obstacleCount * sizeof(VECTOR));
    g_RideObstacleViewPositions =
        HeapAllocTop(g_RideConfig->obstacleCount * sizeof(VECTOR));
    g_RideObstacleVisibility =
        HeapAllocTop(g_RideConfig->obstacleCount * sizeof(s16));
    g_RideObstacleYaws =
        HeapAllocTop(g_RideConfig->obstacleCount * sizeof(u16));
    g_RideObstacleFall =
        HeapAllocTop(g_RideConfig->obstacleCount * sizeof(s16));
    if (g_RideConfig == &s_RideConfigLevel9) {
        g_RideObstacleFallYaws =
            HeapAllocTop(g_RideConfig->obstacleCount * sizeof(u16));
    }
    g_RideObstacleEdges =
        HeapAllocTop(g_RideConfig->obstacleCount * sizeof(s16));
    g_RideObstacleKinds =
        HeapAllocTop(g_RideConfig->obstacleCount * sizeof(s16));
    g_RideGrid = HeapAllocTop(16 * 16 * sizeof(s32));

    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    pos[0] = 0;
    pos[1] = 0;
    pos[2] = 0;

    node = g_RideObstacleShadows;
    for (i = 0; i < 35; i++, node++) {
        //! @bug ActorCreate can return NULL (no free node or heap); it is used
        //! unchecked.
        ent = ActorCreate(ACTOR_CLASS_DTREE, 0);
        data = ent->data;
        data->unk160[RIDE_OBSTACLE_VAR_INDEX] = -1;
        data->unk160[RIDE_OBSTACLE_VAR_PART] = -1;
        data->unk160[RIDE_OBSTACLE_VAR_HIT] = 0;
        data->flags.half[0] |= ENTITY_NO_CULL | ENTITY_HIDDEN;
        data->props.flags &= ~(PROPS_COLLIDABLE | PROPS_ON_PATH);
        EntityPartsHideAll(ent);

        if (g_RideConfig->isBeast == 1) {
            //! @bug ParticleSpawn can return NULL (no node granted or no
            //! sheet); it is used unchecked.
            *node = ParticleSpawn(
                RIDE_SHEET_OBSTACLE_SHADOW, pos, vel, PARTICLE_NO_LIFE);
            (*node)->rotX = 0x400;
            (*node)->rotY = -g_RideHeading;
            (*node)->sprite->scale = 128;
        }
    }
}

// Places the pickup ahead of the player, unless the grid cell in that direction
// is taken, and follows it in view space until its sprite goes to the screen
// (SPRITE_SCREEN) or it falls behind.
void RidePickupUpdate(void) {
    SVECTOR rel;
    VECTOR view;
    VECTOR cell;
    EntityData* data;
    s32 z;

    if (g_RidePickup == NULL) {
        if (g_RideGrid[(((g_RideHeadingSin * 4 + 0x4000) >> 11) << 4) +
                       ((g_RideHeadingCos * 4 + 0x4000) >> 11)] ==
            g_RideFrameCount) {
            g_RidePickupKind = RIDE_PICKUP_NONE;
            return;
        }
        g_RidePickupPosition[0] =
            (g_RidePosition[0] + g_RideHeadingSin * 4) & ~0x7FF;
        g_RidePickupPosition[1] = g_RidePosition[1] - 100;
        g_RidePickupPosition[2] =
            (g_RidePosition[2] + g_RideHeadingCos * 4) & ~0x7FF;
        g_RidePickup = ActorCreate(
            ACTOR_CLASS_EXTRA_LIFE, g_RidePickupKind + EXTRA_LIFE_RIDE_MISSILE);
        //! @bug g_RidePickupKind stays set: RidePlayerUpdate calls this again
        //! only with a pickup or no kind, so none appears until the next reset.
        if (g_RidePickup == NULL) {
            return;
        }
        data = g_RidePickup->data;
        data->flags.half[0] |= ENTITY_NO_CULL;
        data->props.flags &= ~PROPS_ON_PATH;
    }
    if (g_RidePickup->sprite != NULL &&
        (g_RidePickup->sprite->sprite->flags & SPRITE_SCREEN)) {
        g_RidePickup = NULL;
        g_RidePickupKind = RIDE_PICKUP_NONE;
        return;
    }
    cell.vx = g_RidePickupPosition[0] - (g_RidePosition[0] & ~0x7FF);
    cell.vz = g_RidePickupPosition[2] - (g_RidePosition[2] & ~0x7FF);
    g_RideGrid[(((cell.vx + 0x4000) >> 11) << 4) + ((cell.vz + 0x4000) >> 11)] =
        g_RideFrameCount;
    data = g_RidePickup->data;
    rel.vx = g_RidePickupPosition[0] - g_RidePosition[0];
    rel.vy = g_RidePickupPosition[1] - g_RidePosition[1];
    rel.vz = g_RidePickupPosition[2] - g_RidePosition[2];
    gte_ldv0(&rel);
    gte_rtv0tr();
    gte_stlvl(&view);
    data->pathState.x = FIXED(view.vx);
    data->pathState.y = FIXED(view.vy);
    data->pathState.z = FIXED(view.vz);
    z = view.vz + 900;
    view.vz = z - g_RideViewOrigin[2];
    // view.vx is not read again; the ROM computes it.
    view.vx = view.vx - g_RideViewOrigin[0];
    view.vx = ABS(view.vx);
    if (view.vz < 0 || g_RideRestartTimer > 0) {
        g_RidePickup = NULL;
        g_RidePickupKind = RIDE_PICKUP_NONE;
        data->flags.half[0] |= ENTITY_REMOVE;
    }
}

// Particle.update of the particles of RideParticlesSpawn and RideParticlesFill:
// they fall to particleFloorY, where level 6 leaves a flat one that grows.
void RideParticleUpdate(Particle* node) {
    s32 vel[3];
    s32 pos[3];
    s32 floor;
    s32 depth;
    s32 dx;
    s32 z;

    if (node->sprite->scale == 0) {
        return;
    }
    floor = FIXED(g_RideConfig->particleFloorY);
    if (node->y != floor) {
        node->velX = g_RideSteer << 9;
        node->velZ = -g_RideSpeed << 8;
        node->x += FIXED(g_RideConfig->particleStepX);
        node->y += FIXED(g_RideConfig->particleStepY);
        node->z += FIXED(g_RideConfig->particleStepZ);
        if (node->y >= floor) {
            //! @bug x and z are read from the freed node; ParticleFree happens
            //! to leave them.
            ParticleFree(node);
            if (g_RideConfig != &s_RideConfigLevel6) {
                return;
            }
            vel[0] = 0;
            vel[1] = 0;
            vel[2] = 0;
            pos[0] = node->x;
            pos[1] = FIXED(200);
            pos[2] = node->z;
            node = ParticleSpawn(9, pos, vel, PARTICLE_LOOP | PARTICLE_NO_LIFE);
            if (node == NULL) {
                return;
            }
            node->update = RideParticleUpdate;
            node->color.c.r = 84;
            node->color.c.g = 84;
            node->color.c.b = 148;
            node->color.c.step[0] = -4;
            node->color.c.step[1] = -4;
            node->color.c.step[2] = -10;
            node->rotX = 0x400;
            node->rotY = -g_RideHeading;
            node->sprite->scale = 25;
            return;
        }
    } else {
        if (g_RideCrashTimer != 0) {
            node->velX = 0;
            node->velZ = 0;
        } else {
            node->velX = g_RideSteer << 9;
            node->velZ = -g_RideSpeed << 11;
        }
        node->sprite->scale += 5;
    }
    z = (node->z >> 12) + 900;
    depth = z - g_RideViewOrigin[2];
    if (node->sprite == NULL) {
        return;
    }
    if (node->sprite->scale < 103 && depth >= 0) {
        dx = (node->x >> 12) - g_RideViewOrigin[0];
        dx = ABS(dx);
        if (depth >= dx) {
            return;
        }
    }
    ParticleFree(node);
}

void RideParticlesSpawn(void) {
    s32 vel[3];
    s32 pos[3];
    Particle* node;
    s32 count;
    s32 i;

    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    count = g_RideConfig->particleCount;
    for (i = 0; i < count; i++) {
        pos[0] =
            FIXED(g_RideViewOrigin[0] + (RngNext() & g_RideConfig->spawnMaskX) +
                  g_RideConfig->spawnOffsetX);
        pos[1] =
            FIXED(g_RideViewOrigin[1] + (RngNext() & g_RideConfig->spawnMaskY) +
                  g_RideConfig->spawnOffsetY);
        pos[2] =
            FIXED(g_RideViewOrigin[2] + (RngNext() & g_RideConfig->spawnMaskZ) +
                  g_RideConfig->spawnOffsetZ);
        if (g_RideConfig->spawnAddSpeed == 1) {
            pos[2] += FIXED(g_RideSpeed);
        }
        node = ParticleSpawn(g_RideConfig->particleSlot, pos, vel,
                             PARTICLE_LOOP | PARTICLE_NO_LIFE);
        if (node != NULL) {
            node->update = RideParticleUpdate;
            node->color.c.r = g_RideConfig->particleR;
            node->color.c.g = g_RideConfig->particleG;
            node->color.c.b = g_RideConfig->particleB;
            node->sprite->scale = g_RideConfig->particleScale;
        }
    }
}

// The first fill: 30 frames' worth of RideParticlesSpawn's particles.
void RideParticlesFill(void) {
    s32 vel[3];
    s32 pos[3];
    Particle* node;
    s32 count;
    s32 i;

    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    count = g_RideConfig->particleCount * 30;
    for (i = 0; i < count; i++) {
        pos[0] =
            FIXED(g_RideViewOrigin[0] + (RngNext() & g_RideConfig->fillMaskX) +
                  g_RideConfig->fillOffsetX);
        pos[1] =
            FIXED(g_RideViewOrigin[1] + (RngNext() & g_RideConfig->fillMaskY) +
                  g_RideConfig->fillOffsetY);
        pos[2] =
            FIXED(g_RideViewOrigin[2] + (RngNext() & g_RideConfig->fillMaskZ) +
                  g_RideConfig->fillOffsetZ);
        if (g_RideConfig->spawnAddSpeed == 1) {
            //! @bug Lacks the FIXED of RideParticlesSpawn. RideInit also
            //! calls this before RideReset sets the speed and the view origin
            //! it reads.
            pos[2] += g_RideSpeed;
        }
        node = ParticleSpawn(g_RideConfig->particleSlot, pos, vel,
                             PARTICLE_LOOP | PARTICLE_NO_LIFE);
        if (node != NULL) {
            node->update = RideParticleUpdate;
            node->color.c.r = g_RideConfig->particleR;
            node->color.c.g = g_RideConfig->particleG;
            node->color.c.b = g_RideConfig->particleB;
            node->sprite->scale = g_RideConfig->particleScale;
        }
    }
}

// `offset` is added to the entity's 20.12 position.
//! @bug RidePlayerContact and RideEnemyUpdate pass a bare 20 or -20, which
//! moves the explosion by less than one unit.
void RideExplosionSpawn(Entity* ent, s32* offset) {
    s32 vel[3];
    s32 pos[3];
    Particle* node;
    s32 i;

    pos[0] = offset[0] + ent->matrix.t[0];
    pos[1] = offset[1] + ent->matrix.t[1];
    pos[2] = offset[2] + ent->matrix.t[2];
    for (i = 0; i < 6; i++) {
        vel[0] = FIXED(RngRange(-50, 50));
        vel[1] = FIXED(RngRange(-32, 32));
        vel[2] = FIXED(RngRange(-50, 50));
        node = ParticleSpawn(SHEET_EXPLOSION, pos, vel, 0);
        if (node != NULL) {
            node->color.c.r = RngRange(64, 128);
            node->color.c.g = RngRange(64, 128);
            node->color.c.b = RngRange(64, 128);
            node->accelY = 0x4000;
            node->sprite->scale = RngRange(25, 204);
        }
    }
    SfxPlayVoice(SOUND_RIDE_EXPLOSION_A, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                 SFX_NOT_POSITIONAL);
}

void RideObstacleExplosionSpawn(Entity* ent) {
    s32 vel[3];
    s32 pos[3];
    Particle* node;
    s32 i;

    pos[0] = ent->matrix.t[0];
    pos[1] = ent->matrix.t[1];
    pos[2] = ent->matrix.t[2];
    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    node = ParticleSpawn(SHEET_EXPLOSION, pos, vel, 0);
    if (node != NULL) {
        node->color.c.r = RngRange(64, 128);
        node->color.c.g = RngRange(64, 128);
        node->color.c.b = RngRange(64, 128);
        node->sprite->scale = 256;
    }
    for (i = 0; i < 12; i++) {
        vel[0] = FIXED(RngRange(-50, 50));
        vel[1] = FIXED(RngRange(-10, 32));
        vel[2] = FIXED(RngRange(-50, 50));
        node = ParticleSpawn(SHEET_EXPLOSION, pos, vel, 0);
        if (node != NULL) {
            node->color.c.r = RngRange(64, 128);
            node->color.c.g = RngRange(64, 128);
            node->color.c.b = RngRange(64, 128);
            node->accelY = 0x6000;
            node->sprite->scale = RngRange(25, 102);
        }
    }
    SfxPlayVoice(
        SOUND_RIDE_ROCKET_EXPLOSION, 0xFFF, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
}

// 20 sparks thrown toward +x (`side` 0), -x (1) or both, or with a negative
// `burst` a single slow one, `offset[0]` then being cut by a quarter in place.
void RideSparksSpawn(Entity* ent, s32* offset, s32 side, s32 burst) {
    s32 pos[3];
    s32 vel[3];
    Particle* node;
    s32 shade;
    s32 i;

    if (burst < 0) {
        offset[0] -= offset[0] >> 2;
    }
    pos[0] = ent->matrix.t[0] + FIXED(offset[0]);
    pos[1] = ent->matrix.t[1] + FIXED(offset[1]);
    pos[2] = ent->matrix.t[2] + FIXED(offset[2]);
    for (i = 0; i < 20; i++) {
        if (side == 0) {
            vel[0] = FIXED(RngRange(-5, 25));
        } else if (side == 1) {
            vel[0] = FIXED(RngRange(-25, 5));
        } else {
            vel[0] = FIXED(RngRange(-15, 15));
        }
        vel[1] = FIXED(RngRange(-70, 15));
        vel[2] = FIXED(RngRange(-25, 25));
        if (burst < 0) {
            vel[2] >>= 2;
            vel[0] >>= 1;
            vel[1] >>= 1;
        }
        node = ParticleSpawn(SHEET_EXPLOSION, pos, vel, 0);
        if (node != NULL) {
            shade = RngRange(64, 128);
            node->color.c.r = shade;
            node->color.c.g = shade;
            node->color.c.b = shade;
            node->color.c.step[0] = -3;
            node->color.c.step[1] = -3;
            node->color.c.step[2] = -3;
            node->accelY = 0x8000;
            if (burst < 0) {
                node->sprite->scale = RngRange(3, 5);
                i = 20;
            } else {
                node->sprite->scale = RngRange(3, 5);
            }
        }
    }
}

// A puff of exhaust behind the player at `offset`, and its reflection.
void RidePlayerExhaustSpawn(Entity* ent, s32* offset) {
    s32 vel[3];
    s32 pos[3];
    Particle* node;

    pos[0] = offset[0];
    pos[1] = offset[1] + (g_RideJumpHeight >> 14);
    pos[2] = offset[2];
    VectorRotateZ(pos, -g_RideSteer - g_RideKnockSteer);
    VectorRotateY(pos, -g_RideYaw);
    pos[0] <<= 12;
    pos[1] <<= 12;
    pos[2] <<= 12;
    pos[0] += ent->matrix.t[0];
    pos[1] += ent->matrix.t[1];
    pos[2] += ent->matrix.t[2];
    vel[0] = pos[0] >> 4;
    vel[1] = 0;
    vel[2] = -g_RideSpeed << 8;
    node = ParticleSpawn(7, pos, vel, PARTICLE_SHRINK_END | PARTICLE_FADE_END);
    if (node != NULL) {
        node->sprite->scale = 38;
        node->scaleStep = -2;
        node->color.c.r = 128;
        node->color.c.g = 128;
        node->color.c.b = 255;
        node->color.c.step[0] = RngRange(-24, -16);
        node->color.c.step[1] = RngRange(-32, -24);
        node->color.c.step[2] = RngRange(-4, -2);
        node->rotY = -g_RideYaw;
    }
    if (!g_RideConfig->isBeast && g_RideConfig->hasPlayerMirror == 1) {
        pos[1] = FIXED(224) - ent->matrix.t[1];
        node = ParticleSpawn(7, pos, vel, PARTICLE_FADE_END);
        if (node != NULL) {
            node->sprite->scale = 38;
            node->scaleStep = -2;
            node->color.c.r = 32;
            node->color.c.g = 32;
            node->color.c.b = 64;
            node->color.c.step[0] = RngRange(-24, -16);
            node->color.c.step[1] = RngRange(-32, -24);
            node->color.c.step[2] = RngRange(-4, -2);
            node->rotY = -g_RideYaw;
        }
    }
}

// A puff of exhaust behind the enemy at `offset`, and its reflection.
void RideEnemyExhaustSpawn(Entity* ent, s32* offset) {
    s32 vel[3];
    s32 pos[3];
    EntityData* data = ent->data;
    Particle* node;

    pos[0] = offset[0];
    pos[1] = offset[1] + (g_RideEnemyJumpHeight >> 14);
    pos[2] = offset[2];
    VectorRotateZ(pos, -(g_RideEnemySteer >> 1));
    VectorRotateY(pos, -g_RideEnemyYaw);
    pos[0] <<= 12;
    pos[1] <<= 12;
    pos[2] <<= 12;
    pos[0] += ent->matrix.t[0];
    pos[1] += ent->matrix.t[1];
    pos[2] += ent->matrix.t[2];
    vel[0] = (data->pathState.x - g_RideEnemyPrevViewPosition[0]) * 2;
    vel[1] = (data->pathState.y - g_RideEnemyPrevViewPosition[1]) * 2;
    vel[2] = (data->pathState.z - g_RideEnemyPrevViewPosition[2]) * 2;
    node = ParticleSpawn(
        7, pos, vel,
        PARTICLE_PRIORITY_HIGH | PARTICLE_SHRINK_END | PARTICLE_FADE_END);
    if (node != NULL) {
        node->sprite->scale = 100;
        node->scaleStep = -50;
        node->color.c.r = g_RideConfig->exhaustR << 1;
        node->color.c.g = g_RideConfig->exhaustG << 1;
        node->color.c.b = g_RideConfig->exhaustB << 1;
        node->rotY = -g_RideEnemyYaw;
    }
    if (g_RideConfig->hasEnemyMirror == 1) {
        pos[1] = FIXED(424) - ent->matrix.t[1];
        node = ParticleSpawn(
            7, pos, vel,
            PARTICLE_PRIORITY_HIGH | PARTICLE_SHRINK_END | PARTICLE_FADE_END);
        if (node != NULL) {
            node->sprite->scale = 100;
            node->scaleStep = -50;
            node->color.c.r = g_RideConfig->exhaustR >> 1;
            node->color.c.g = g_RideConfig->exhaustG >> 1;
            node->color.c.b = g_RideConfig->exhaustB >> 1;
            node->rotY = -g_RideEnemyYaw;
        }
    }
}

void RideSpraySpawn(Entity* ent, s32* offset, s32 shade) {
    s32 vel[3];
    s32 pos[3];
    Particle* node;

    if ((g_RideFrameCount + 2) & 1) {
        return;
    }
    pos[0] = offset[0];
    pos[1] = offset[1];
    pos[2] = offset[2];
    VectorRotateY(pos, -g_RideYaw);
    pos[0] <<= 12;
    pos[1] <<= 12;
    pos[2] <<= 12;
    pos[0] += ent->matrix.t[0];
    pos[1] += FIXED(g_RideViewOrigin[1] - 70);
    pos[2] += ent->matrix.t[2];
    vel[0] = FIXED(RngRange(-4, 4) + (g_RideYaw >> 5));
    vel[1] = FIXED(RngRange(-4, 4));
    vel[2] = -FIXED(20);
    node = ParticleSpawn(6, pos, vel, 0);
    if (node != NULL) {
        node->color.c.r = shade;
        node->color.c.g = shade;
        node->color.c.b = shade;
        node->color.c.step[0] = -3;
        node->color.c.step[1] = -3;
        node->color.c.step[2] = -3;
        node->sprite->scale = 35;
    }
}

static inline void RideMaxSpeedReset(void) {
    if (g_ScriptGlobals.vars.difficulty == DIFFICULTY_EASY) {
        g_RideMaxSpeed = g_RideConfig->maxSpeedEasy;
    } else {
        g_RideMaxSpeed = g_RideConfig->maxSpeed;
    }
}

void RideReset(void) {
    EntityData* data = g_RidePlayer->data;
    TexAnim* first;

    data->props.rot[1].angle = 0x800;
    data->props.hitPoints = 999;
    data->props.facing = 0;
    data->props.clipRequest = 0;
    data->props.clipSlopeNeg = 0;
    data->props.clipSlopePos = 0;
    data->animTime = 0;
    data->flags.half[0] |= ENTITY_NO_CULL;
    data->props.flags &= ~PROPS_ON_PATH;
    data->animFlags &= ~ANIM_ENDED;
    first = data->texAnims;
    g_RideRestartTimer = 0;
    if (first != NULL && data->texAnimCount != 0) {
        first->flags |= TEX_ANIM_REFRESH;
        first->frameStep = 0;
        if (g_RideCrashCount >= 2) {
            first->frame = 0x200;
        } else {
            first->frame = 0x100;
        }
    }
    g_RideLastObstacle = -1;
    g_RideLandSoundPlayed = 1;
    g_RideHeading = 0;
    g_RideKnockSteer = 0;
    g_RideExitOffsetZ = 0;
    g_RideContactCooldown = 0;
    D_80077A28 = 0;
    g_RideShakeTimer = 0;
    g_RideBobPhase = 0;
    g_RideGruntCount = 0;
    g_RideSteer = 0;
    g_RideCrashTimer = 0;
    g_RideWreckTimer = 0;
    g_RideControlLockTimer = 0;
    g_RideLeftDamage = 0;
    g_RideRightDamage = 0;
    g_RideJumpAmplitude = 0;
    g_RideJumpPhase = 0;
    g_RideJumpHeight = 0;
    g_RideBurnTimer = 0;
    g_RideBurnVoice = 0;
    g_RideSpeed = g_RideConfig->baseSpeed;
    g_RideViewOrigin[1] = 224;
    g_RideViewOrigin[2] = -5376;
    g_RideCrashViewPosition[0] = 0;
    g_RideViewOrigin[0] = 0;
    g_RideCrashViewPosition[1] = -FIXED(228);
    g_RideCrashViewPosition[2] = -FIXED(6149);
    g_RidePosition[0] = 0;
    g_RidePosition[1] = 0;
    g_RidePosition[2] = 0;
    g_RideHomingShotCount = 0;
    g_RideTripFrames = 0;
    g_RideWindVoice = 0;
    g_RideIceScrapeVoice = 0;
    g_RideFireHeld = 0;
    RideMaxSpeedReset();
    g_RideBikeVoice = 0;
    g_RideContactAction = 0;
    g_RideTurnSoundPlayed = 0;
    g_RideYellPlayed = 0;
    g_RideLastAction = -1;
    g_RideSmallMotorLevel = 0;
    g_RideSmallMotorTimer = 0;
    g_RideBigMotorLevel = 0;
    g_RideBigMotorTimer = 0;
    RideEnemyReset();
    RideObstaclesInit();
    if (!g_RideConfig->isBeast) {
        RideWeaponsReset();
    } else {
        g_ScriptGlobals.vars.missileAmmo = 0;
        g_ScriptGlobals.vars.homingAmmo = 0;
    }
    WeaponSelect(data, WEAPON_ANY);
    if (g_RideConfig->hasLensFlare == 1) {
        RideLensFlareReset();
    }
    if (g_RideConfig->hasStars == 1) {
        RideStarsReset();
    }
    if (g_RideConfig->hasPlayerMirror == 1) {
        data = g_RidePlayerMirror->data;
        data->props.flags &= ~(PROPS_COLLIDABLE | PROPS_ON_PATH);
    }
    EntityPartsShowAll(g_RidePlayer);
    if (!g_RideConfig->isBeast) {
        EntityPartSwap(g_RidePlayer, -1, RIDE_BIKE_PART_MIRROR_BODY);
        EntityPartSwap(g_RidePlayer, -1, RIDE_BIKE_PART_MIRROR_LEFT_POD);
        EntityPartSwap(g_RidePlayer, -1, RIDE_BIKE_PART_MIRROR_RIGHT_POD);
        EntityPartSwap(g_RidePlayer, -1, RIDE_BIKE_PART_CRASHED_BODY);
        if (g_RideConfig->hasPlayerMirror == 1) {
            EntityPartsHideAll(g_RidePlayerMirror);
            EntityPartSwap(g_RidePlayerMirror, RIDE_BIKE_PART_MIRROR_BODY, -1);
            EntityPartSwap(
                g_RidePlayerMirror, RIDE_BIKE_PART_MIRROR_LEFT_POD, -1);
            EntityPartSwap(
                g_RidePlayerMirror, RIDE_BIKE_PART_MIRROR_RIGHT_POD, -1);
        }
    }
    g_ScriptGlobals.vars.bgLayers[0].originY = g_RideConfig->bgOriginY;
    g_ScriptGlobals.vars.bgLayers[1].originY = g_RideConfig->bgOriginY;
    g_RideHelpActor = NULL;
}

void RideInit(ScriptCtx* ctx) {
    Entity* ent;
    EntityData* data;

    ent = ctx->entity;
    data = ent->data;
    if (data->classId == ACTOR_CLASS_WEX) {
        g_RidePlayer = ent;
        switch (g_ScriptGlobals.vars.rideConfig) {
        case 1:
            g_RideConfig = &s_RideConfigLevel3;
            SetFogNearFar(10000, 18500, 261);
            break;
        case 2:
            g_RideConfig = &s_RideConfigLevel6;
            SetFogNearFar(10000, 30000, 261);
            break;
        case 3:
            g_RideConfig = &s_RideConfigLevel9;
            SetFogNearFar(10000, 23600, 261);
            break;
        case 4:
            g_RideConfig = &s_RideConfigLevel13;
            SetFogNearFar(18400, 29700, 261);
            break;
        }
        SetFarColor(0, 0, 0);
        BgColorSet(g_RideConfig->bgR, g_RideConfig->bgG, g_RideConfig->bgB);
        g_RideCrashCount = 0;
        if (g_RideConfig->hasPlayerMirror == 1) {
            //! @bug ActorCreate can return NULL (no free node or heap); it is
            //! used unchecked here and in the three calls below.
            g_RidePlayerMirror = ActorCreate(ACTOR_CLASS_BOAT, 0);
            if (!g_RideConfig->isBeast) {
                EntityPartsHideAll(g_RidePlayerMirror);
                EntityPartSwap(
                    g_RidePlayerMirror, RIDE_BIKE_PART_MIRROR_BODY, -1);
                EntityPartSwap(
                    g_RidePlayerMirror, RIDE_BIKE_PART_MIRROR_LEFT_POD, -1);
                EntityPartSwap(
                    g_RidePlayerMirror, RIDE_BIKE_PART_MIRROR_RIGHT_POD, -1);
            }
        }
        g_RideEnemy = ActorCreate(ACTOR_CLASS_DBADDIE, 0);
        if (g_RideConfig->hasEnemyMirror == 1) {
            g_RideEnemyMirror = ActorCreate(ACTOR_CLASS_DBADDIE, 0);
        }
        RideObstaclesCreate();
        if (g_RideConfig->hasLensFlare == 1) {
            RideLensFlareCreate();
        }
        if (g_RideConfig->hasStars == 1) {
            RideStarsCreate();
        }
        if (g_RideConfig->hasParticles == 1) {
            RideParticlesFill();
        }
        RideReset();
        g_RideHelpActor = ActorCreate(ACTOR_CLASS_HELP, 2);
        data = g_RideHelpActor->data;
        data->props.flags &= ~(PROPS_COLLIDABLE | PROPS_ON_PATH);
        data->flags.half[0] |= ENTITY_NO_CULL;
    } else {
        data->props.flags &= ~(PROPS_COLLIDABLE | PROPS_ON_PATH);
    }
}

// Moves the obstacles into view space. One that leaves the grid is recorded in
// g_RideObstacleEdges with its side (1 +x, 2 -x, 3 +z, 4 -z) and comes back at
// the opposite one as a new obstacle.
void RideObstaclesUpdate(void) {
    SVECTOR rel;
    VECTOR cell;
    VECTOR view;
    s32 depthOffset;
    s32 dist;
    EntityData* data;
    Entity* ent;
    s32 i;
    s32 j;

    g_RideFrameCount++;
    if (g_RideFrameCount == 0) {
        g_RideFrameCount = 1;
        for (i = 0; i < 16; i++) {
            for (j = 0; j < 16; j++) {
                g_RideGrid[i * 16 + j] = 0;
            }
        }
    }

    for (i = 0; i < g_RideConfig->obstacleCount; i++) {
        if (g_RideObstacleEdges[i] != 0) {
            continue;
        }
        cell.vx = g_RideObstaclePositions[i].vx - (g_RidePosition[0] & ~0x7FF);
        cell.vz = g_RideObstaclePositions[i].vz - (g_RidePosition[2] & ~0x7FF);
        if (cell.vx >= 0x4000) {
            g_RideObstacleEdges[i] = 1;
        } else if (cell.vx < -0x4000) {
            g_RideObstacleEdges[i] = 2;
        } else if (cell.vz >= 0x4000) {
            g_RideObstacleEdges[i] = 3;
        } else if (cell.vz < -0x4000) {
            g_RideObstacleEdges[i] = 4;
        } else {
            g_RideGrid[(((cell.vx + 0x4000) >> 11) << 4) +
                       ((cell.vz + 0x4000) >> 11)] = g_RideFrameCount;
            rel.vx = g_RideObstaclePositions[i].vx - g_RidePosition[0];
            rel.vy = g_RideObstaclePositions[i].vy - g_RidePosition[1];
            rel.vz = g_RideObstaclePositions[i].vz - g_RidePosition[2];
            gte_ldv0(&rel);
            gte_rtv0tr();
            gte_stlvl(&view);
            g_RideObstacleViewPositions[i].vx = view.vx;
            g_RideObstacleViewPositions[i].vy = view.vy;
            g_RideObstacleViewPositions[i].vz = view.vz;
            // Two statements: in one expression fold reassociates the - 900.
            depthOffset = g_RideConfig->viewDepthOffset - 900;
            view.vz -= g_RideViewOrigin[2] + depthOffset;
            if (view.vz > 0) {
                dist = view.vx - g_RideViewOrigin[0];
                if (dist < 0) {
                    dist = -dist;
                }
                if (dist < view.vz) {
                    switch (g_RideObstacleVisibility[i]) {
                    case RIDE_OBSTACLE_HIDDEN:
                    case RIDE_OBSTACLE_SHOWN:
                        g_RideObstacleVisibility[i] = RIDE_OBSTACLE_VISIBLE;
                        break;
                    case RIDE_OBSTACLE_VISIBLE:
                        g_RideObstacleVisibility[i] = RIDE_OBSTACLE_SKIPPED;
                        break;
                    }
                    continue;
                }
            }
            g_RideObstacleVisibility[i] = RIDE_OBSTACLE_HIDDEN;
        }
    }

    for (i = 0; i < g_RideConfig->obstacleCount; i++) {
        if (g_RideObstacleEdges[i] == 0) {
            continue;
        }
        if (i == g_RideLastObstacle) {
            g_RideLastObstacle = -1;
        }
        g_RideObstacleVisibility[i] = RIDE_OBSTACLE_HIDDEN;
        switch (g_RideObstacleEdges[i]) {
        case 1:
            rel.vx = 0;
            rel.vz = RngNext() & 0x7FFF;
            break;
        case 2:
            rel.vx = 0x7FFF;
            rel.vz = RngNext() & 0x7FFF;
            break;
        case 3:
            rel.vx = RngNext() & 0x7FFF;
            rel.vz = 0;
            break;
        case 4:
            rel.vx = RngNext() & 0x7FFF;
            rel.vz = 0x7FFF;
            break;
        }
        if (g_RideGrid[((rel.vx >> 11) << 4) + (rel.vz >> 11)] ==
            g_RideFrameCount) {
            continue;
        }
        g_RideGrid[((rel.vx >> 11) << 4) + (rel.vz >> 11)] = g_RideFrameCount;
        g_RideObstaclePositions[i].vx =
            (g_RidePosition[0] & ~0x7FF) + ((rel.vx - 0x4000) & ~0x7FF) +
            (RngNext() & 0x3FF);
        g_RideObstaclePositions[i].vy = 0;
        g_RideObstaclePositions[i].vz =
            (g_RidePosition[2] & ~0x7FF) + ((rel.vz - 0x4000) & ~0x7FF) +
            (RngNext() & 0x3FF);
        g_RideObstacleYaws[i] = RngNext() & 0xFFF;
        g_RideObstacleFall[i] = 0;
        if (g_RideConfig == &s_RideConfigLevel9) {
            g_RideObstacleFallYaws[i] = 0;
        }
        g_RideObstacleKinds[i] = RngNext() & 1;
        if ((RngNext() & 0xFFF) >= 0xE75) {
            if (g_RideConfig->isBeast == 1 && g_RideGruntCount < 2 &&
                (RngNext() & 3) == 1) {
                ent = ActorCreate(ACTOR_CLASS_GRUNTA, 0);
                if (ent != NULL) {
                    data = ent->data;
                    data->flags.half[0] |= ENTITY_NO_CULL;
                    data->unk160[RIDE_GRUNT_VAR_OBSTACLE] = i;
                    data->props.flags &= ~PROPS_ON_PATH;
                    data->pathState.x =
                        FIXED(g_RideObstacleViewPositions[i].vx);
                    g_RideGruntCount++;
                    data->pathState.y =
                        FIXED(g_RideObstacleViewPositions[i].vy);
                    data->pathState.z =
                        FIXED(g_RideObstacleViewPositions[i].vz);
                    data->props.rot[1].angle =
                        g_RideObstacleYaws[i] - g_RideHeading;
                    g_RideObstacleKinds[i] = RIDE_OBSTACLE_GRUNT;
                    g_RideObstacleYaws[i] = 0;
                } else {
                    g_RideObstacleKinds[i] = RIDE_OBSTACLE_SOLID_A;
                }
            } else if (g_RideConfig == &s_RideConfigLevel6 &&
                       (RngNext() & 0xFFF) >= 0xE75) {
                g_RideObstacleKinds[i] = RIDE_OBSTACLE_TOWER;
            } else {
                g_RideObstacleKinds[i] += RIDE_OBSTACLE_LOW_A;
                if (g_RideConfig->isBeast == 1 &&
                    g_RideObstacleKinds[i] == RIDE_OBSTACLE_LOW_A) {
                    g_RideObstacleYaws[i] = 0;
                }
            }
        }
        rel.vx = g_RideObstaclePositions[i].vx - g_RidePosition[0];
        rel.vy = g_RideObstaclePositions[i].vy - g_RidePosition[1];
        rel.vz = g_RideObstaclePositions[i].vz - g_RidePosition[2];
        gte_ldv0(&rel);
        gte_rtv0tr();
        gte_stlvl(&view);
        g_RideObstacleViewPositions[i].vx = view.vx;
        g_RideObstacleViewPositions[i].vy = view.vy;
        g_RideObstacleViewPositions[i].vz = view.vz;
        view.vz -= g_RideViewOrigin[2] - 900;
        if (view.vz > 0) {
            dist = view.vx - g_RideViewOrigin[0];
            if (dist < 0) {
                dist = -dist;
            }
            if (dist < view.vz) {
                switch (g_RideObstacleVisibility[i]) {
                case RIDE_OBSTACLE_HIDDEN:
                case RIDE_OBSTACLE_SHOWN:
                    g_RideObstacleVisibility[i] = RIDE_OBSTACLE_VISIBLE;
                    break;
                case RIDE_OBSTACLE_VISIBLE:
                    g_RideObstacleVisibility[i] = RIDE_OBSTACLE_SKIPPED;
                    break;
                }
            }
        }
        g_RideObstacleEdges[i] = 0;
    }
}

void RideBurnSpawn(Entity* ent, s32 framesLeft) {
    s32 pos[3];
    s32 vel[3];
    Particle* node;
    s32 shade;

    if (g_RideFrameCount & 1) {
        return;
    }
    if (framesLeft >= 31) {
        pos[0] = ent->matrix.t[0];
        pos[1] = ent->matrix.t[1];
        pos[2] = ent->matrix.t[2];
        vel[0] = FIXED(RngRange(-1, 1));
        vel[1] = FIXED(RngRange(-1, 1));
        vel[2] = FIXED(RngRange(-20, -50));
        node = ParticleSpawn(SHEET_EXPLOSION, pos, vel, 0);
        if (node == NULL) {
            return;
        }
        shade = RngRange(64, 128);
        node->color.c.r = shade;
        node->color.c.g = shade;
        node->color.c.b = shade;
        node->color.c.step[0] = -3;
        node->color.c.step[1] = -3;
        node->color.c.step[2] = -3;
        node->sprite->scale = RngRange(30, 60);
    } else {
        pos[0] = ent->matrix.t[0];
        pos[1] = ent->matrix.t[1];
        pos[2] = ent->matrix.t[2];
        vel[0] = FIXED(RngRange(-1, 1));
        vel[1] = FIXED(RngRange(-1, 1));
        vel[2] = FIXED(RngRange(-20, -50));
        node = ParticleSpawn(7, pos, vel, 0);
        if (node == NULL) {
            return;
        }
        node->color.c.r = 112;
        node->color.c.g = 112;
        node->color.c.b = 112;
        node->color.c.step[0] = -3;
        node->color.c.step[1] = -3;
        node->color.c.step[2] = -3;
        node->scaleStep = -5;
        node->sprite->scale = RngRange(30, 60);
    }
}

static inline void RideLevelWin(void) {
    g_ScriptGlobals.vars.levelEnd = 1;
    g_ScriptGlobals.vars.levelResult = LEVEL_RESULT_NONE;
}

static inline void RideMotorsUpdate(void) {
    if (g_RideSmallMotorTimer == 0 || g_RideEnemyHits <= 0) {
        PadSetSmallMotor(0, 0);
        g_RideSmallMotorLevel = 0;
    } else {
        PadSetSmallMotor(0, (u8)g_RideSmallMotorLevel);
        g_RideSmallMotorTimer--;
    }
    if (g_RideBigMotorTimer == 0 || g_RideEnemyHits <= 0) {
        PadSetBigMotor(0, 0);
        g_RideBigMotorLevel = 0;
    } else {
        PadSetBigMotor(0, (u8)g_RideBigMotorLevel);
        g_RideBigMotorTimer--;
    }
}

static inline void RidePlayerBurnUpdate(Entity* ent, EntityData* data) {
    if (g_RideBurnTimer > 0) {
        g_RideBurnTimer--;
        RideBurnSpawn(ent, g_RideBurnTimer);
        if (g_RideBurnTimer >= 31) {
            EntityApplyDamage(data, -3);
            RIDE_SMALL_MOTOR(127, 1);
            RIDE_BIG_MOTOR(20, 1);
            if (g_RideBurnVoice == 0) {
                g_RideBurnVoice =
                    SfxPlayVoice(SOUND_RIDE_FIRE_LOOP, SFX_VOLUME_FULL,
                                 SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
                SfxPlayVoice(SOUND_RIDE_BURN_TORTURE, SFX_VOLUME_FULL,
                             SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
            } else if (g_RideEnemyHits > 0) {
                SfxVoiceUpdate(
                    g_RideBurnVoice, SOUND_RIDE_FIRE_LOOP, SFX_VOLUME_FULL,
                    SFX_PAN_CENTER, SFX_PITCH_NORMAL);
            }
        } else {
            g_RideBurnVoice = 0;
        }
    }
}

// Flat against the obstacle: 75 frames after the crash he slides down it, and
// once he is below the ground the level restarts or ends.
static inline void RidePlayerCrashFall(EntityData* data) {
    if (data->props.clipRequest == RIDE_BIKE_CLIP_IDLE) {
        ENTITY_SET_CLIP(data, RIDE_BIKE_CLIP_CRASHED);
    }
    if (g_RideCrashTimer >= 76) {
        if (g_RideCrashTimer == 76) {
            SfxPlayVoice(SOUND_RIDE_MOMMY, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                         SFX_NOT_POSITIONAL);
        }
        if (data->pathState.y < FIXED(300)) {
            data->pathState.y += FIXED((data->props.rot[0].angle - 0x400) >> 4);
            data->props.rot[0].angle += (0x800 - data->props.rot[0].angle) >> 6;
        } else {
            if (g_RideRestartTimer == 0 && g_ScriptGlobals.vars.levelEnd == 0) {
                SfxPlayVoice(SOUND_RIDE_SPLASH, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                             SFX_NOT_POSITIONAL);
                if (g_RideConfig == &s_RideConfigLevel6) {
                    SfxPlayVoice(SOUND_RIDE_SLAM, SFX_VOLUME_FULL,
                                 SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
                }
            }
            if (g_ScriptGlobals.vars.levelEnd == 0 && g_RideRestartTimer == 0) {
                if (g_ScriptGlobals.vars.lives == 0) {
                    g_ScriptGlobals.vars.levelEnd = 1;
                    g_ScriptGlobals.vars.levelResult = LEVEL_RESULT_CONTINUE;
                } else {
                    g_ScriptGlobals.vars.irisRequest = IRIS_CLOSE;
                    g_RideRestartTimer = 1;
                    g_RideCrashCount++;
                }
            }
        }
    }
}

static inline void RidePlayerWreckMove(EntityData* data) {
    s32 y = FIXED(g_RideViewOrigin[1] - 30);

    data->pathState.y = y;
    if (g_RideConfig == &s_RideConfigLevel13) {
        data->pathState.y = y - FIXED(60);
        if (g_RideSpeed > 64) {
            g_RideSpeed = 64;
        }
        g_RideJumpPhase += 0x96;
        data->props.rot[1].angle += 0x100;
        data->pathState.z += FIXED(g_RideSpeed);
    } else if (g_RideConfig == &s_RideConfigLevel3) {
        data->pathState.y = y - FIXED(110);
        if (g_RideSpeed >= 16) {
            g_RideSpeed = 15;
        }
        data->props.rot[1].angle += 0xD;
        data->props.rot[0].angle += 0x1D;
        data->pathState.z += FIXED(g_RideSpeed);
    } else {
        data->pathState.y = y - g_RideJumpAmplitude * SINE(g_RideJumpPhase);
        if (g_RideSpeed > 128) {
            g_RideSpeed = 128;
        } else if (g_RideSpeed >= 9) {
            g_RideSpeed -= 8;
        } else {
            g_RideSpeed = 0;
        }
        g_RidePosition[0] += (g_RideHeadingSin * g_RideSpeed) >> 12;
        g_RidePosition[2] += (g_RideHeadingCos * g_RideSpeed) >> 12;
    }
}

// Level 6: a lower bounce each time. Levels 3 and 13: the amplitude only counts
// down to the restart.
static inline void RidePlayerWreckBounce(EntityData* data) {
    g_RideJumpPhase -= 0x800;
    if (g_RideConfig == &s_RideConfigLevel6) {
        g_RideJumpAmplitude >>= 2;
        if (g_RideJumpAmplitude == 0 && g_ScriptGlobals.vars.levelEnd == 0 &&
            g_RideRestartTimer == 0) {
            RIDE_RESTART_OR_FAIL();
        }
    } else {
        g_RideJumpAmplitude -= 20;
        if (g_RideJumpAmplitude == 0 && g_ScriptGlobals.vars.levelEnd == 0 &&
            g_RideRestartTimer == 0) {
            RIDE_RESTART_OR_FAIL();
        }
    }
    if (g_RideJumpAmplitude < 30 &&
        data->props.clipRequest != RIDE_BIKE_CLIP_IDLE) {
        ENTITY_SET_CLIP(data, RIDE_BIKE_CLIP_IDLE);
    }
}

// The bike's engine, or the wind around the beast.
static inline void RidePlayerVoiceUpdate(void) {
    if (!g_RideConfig->isBeast) {
        if (g_RideBikeVoice == 0) {
            g_RideBikeVoice = SfxPlayVoice(SOUND_RIDE_BIKE_LOOP, 0x1FFF,
                                           SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
        } else if (g_RideEnemyHits > 0) {
            SfxVoiceUpdate(
                g_RideBikeVoice, SOUND_RIDE_BIKE_LOOP, 0x1FFF, SFX_PAN_CENTER,
                g_RideSpeed * 40 / g_RideMaxSpeed + SFX_PITCH_NORMAL);
        }
    } else {
        if (g_RideWindVoice == 0) {
            g_RideWindVoice = SfxPlayVoice(SOUND_RIDE_DESERT_WIND_LOOP, 0x1FFF,
                                           SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
        } else if (g_RideEnemyHits > 0) {
            SfxVoiceUpdate(g_RideWindVoice, SOUND_RIDE_DESERT_WIND_LOOP, 0x1FFF,
                           SFX_PAN_CENTER, SFX_PITCH_NORMAL);
        }
    }
}

static inline void RideBeastDeathUpdate(EntityData* data) {
    if (((data->animFlags & ANIM_ENDED) &&
         data->props.clipRequest == RIDE_BEAST_CLIP_GET_UP) ||
        data->props.clipRequest == RIDE_BEAST_CLIP_RUN) {
        ENTITY_SET_CLIP(data, RIDE_BEAST_CLIP_DEATH);
        SfxPlayVoice(SOUND_RIDE_BEAST_TRIP, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                     SFX_NOT_POSITIONAL);
    } else if (data->props.clipRequest == RIDE_BEAST_CLIP_DEAD &&
               g_RideWreckTimer == 0) {
        g_RideWreckTimer = 1;
        g_ScriptGlobals.vars.lives--;
    }
}

static inline void RideSteerSoundsUpdate(void) {
    if (ABS(g_RideSteer) > 0xDC) {
        if (g_RideTurnSoundPlayed == 0) {
            SfxPlayVoice(SOUND_RIDE_BIKE_TURN, 0x1FFF, SFX_PAN_CENTER,
                         SFX_NOT_POSITIONAL);
            g_RideTurnSoundPlayed = 1;
        }
    } else {
        g_RideTurnSoundPlayed = 0;
    }
    if (ABS(g_RideSteer) > 0x12C) {
        if (g_RideConfig == &s_RideConfigLevel13) {
            if (g_RideIceScrapeVoice == 0) {
                g_RideIceScrapeVoice =
                    SfxPlayVoice(SOUND_RIDE_ICE_SCRAPE_LOOP, 0x1FFF,
                                 SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
            } else {
                SfxVoiceUpdate(g_RideIceScrapeVoice, SOUND_RIDE_ICE_SCRAPE_LOOP,
                               0x1FFF, SFX_PAN_CENTER, SFX_PITCH_NORMAL);
            }
        }
    } else {
        g_RideIceScrapeVoice = 0;
    }
}

static inline void RidePlayerSteerUpdate(void) {
    s32 delta;

    if (g_RideEnemyHits > 0 && !g_RideConfig->isBeast) {
        if (g_RideConfig == &s_RideConfigLevel13) {
            delta = g_Pads[0].leftX * -2 - g_Pads[0].leftX - g_RideSteer;
            if (g_RideJumpHeight < FIXED(60)) {
                g_RideSteer += delta >> 1;
            } else {
                g_RideSteer += delta >> 2;
            }
        } else {
            delta = -g_Pads[0].leftX * 2 - g_RideSteer;
            if (g_RideJumpHeight < FIXED(60)) {
                g_RideSteer += delta >> 2;
            } else {
                g_RideSteer += delta >> 4;
            }
        }
        RideSteerSoundsUpdate();
    } else if (g_RideEnemyHits > 0 && g_RideControlLockTimer == 0) {
        delta = -g_Pads[0].leftX * 2 - g_RideSteer;
        if (g_RideJumpHeight < FIXED(60)) {
            g_RideSteer += delta >> 2;
        } else {
            g_RideSteer += delta >> 4;
        }
    } else {
        g_RideSteer -= g_RideSteer >> 2;
        if (ABS(g_RideSteer) < 4) {
            g_RideSteer = 0;
        }
    }
}

static inline void RidePlayerSpeedUp(void) {
    if (g_RideSpeed < g_RideMaxSpeed) {
        if (g_Pads[0].rightY < 0) {
            g_RideSpeed = g_RideConfig->baseSpeed +
                          (((g_RideMaxSpeed - g_RideConfig->baseSpeed) *
                            -g_Pads[0].rightY) >>
                           7);
        } else if (g_RideMaxSpeed - 20 >= g_RideSpeed) {
            g_RideSpeed += 20;
        }
    } else if (g_RideMaxSpeed + 16 < g_RideSpeed) {
        g_RideSpeed -= 16;
    } else {
        g_RideSpeed = g_RideMaxSpeed;
    }
}

static inline void RideBeastTripUpdate(EntityData* data) {
    if (data->props.clipRequest == RIDE_BEAST_CLIP_TRIP) {
        g_RideTripFrames++;
        if (g_RideTripFrames == 20) {
            RIDE_SMALL_MOTOR(155, 20);
            RIDE_BIG_MOTOR(200, 20);
            SfxPlayVoice(SOUND_RIDE_BEAST_FALL, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                         SFX_NOT_POSITIONAL);
        }
    } else {
        g_RideTripFrames = 0;
    }
}

// Slows down to the base speed (a lower one jumps up to it), or to a stop while
// the beast is out of control.
static inline void RidePlayerCoast(void) {
    if (g_RideConfig->isBeast == 1 && g_RideControlLockTimer != 0) {
        if (g_RideSpeed < 5) {
            g_RideSpeed = 0;
        } else {
            g_RideSpeed -= 4;
        }
    } else {
        if (g_RideConfig->baseSpeed + 4 < g_RideSpeed) {
            g_RideSpeed -= 4;
        } else {
            g_RideSpeed = g_RideConfig->baseSpeed;
        }
    }
}

static inline void RideMissileCreate(ScriptCtx* ctx, s32 slot) {
    WeaponFire(ctx);
    if (g_SpawnedActor != NULL) {
        EntityData* shotData = g_SpawnedActor->data;

        shotData->unk160[RIDE_MISSILE_VAR_SLOT] = slot;
        if (shotData->classId == ACTOR_CLASS_MISSILE1 &&
            g_RideEnemyInRangeTimer >= 16) {
            g_RideMissiles[slot].homing = 1;
            g_RideHomingShotCount++;
        } else {
            g_RideMissiles[slot].homing = 0;
        }
        g_RideMissiles[slot].y = g_RidePosition[1] - 160;
        g_RideMissiles[slot].state = RIDE_MISSILE_LOWERING;
        SfxPlayVoice(SOUND_RIDE_PICKUP, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                     SFX_NOT_POSITIONAL);
    }
}

static inline void RideBeastJumpStart(EntityData* data) {
    u16 clip = data->props.clipRequest;

    if (!(clip >= RIDE_BEAST_CLIP_TRIP && clip <= RIDE_BEAST_CLIP_DOWN) &&
        data->props.hitPoints != 0 &&
        (g_Pads[0].defaultButtons & (BUTTON_SQUARE | BUTTON_R3)) &&
        g_RideJumpAmplitude == 0) {
        if (clip == RIDE_BEAST_CLIP_COAST) {
            ENTITY_SET_CLIP(data, RIDE_BEAST_CLIP_JUMP_START);
        } else {
            ENTITY_SET_CLIP(data, RIDE_BEAST_CLIP_RUN_JUMP_START);
        }
        g_RideJumpPhase = 0;
        g_RideJumpAmplitude = 200;
    }
}

// The dead beast runs out of speed; then the life is over.
static inline void RideBeastStopUpdate(EntityData* data) {
    g_RideSteer = 0;
    g_RideControlLockTimer--;
    if (data->props.clipRequest == RIDE_BEAST_CLIP_TRIP) {
        g_RideTripFrames++;
        if (g_RideTripFrames == 20) {
            SfxPlayVoice(SOUND_RIDE_BEAST_FALL, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                         SFX_NOT_POSITIONAL);
            RIDE_SMALL_MOTOR(155, 20);
            RIDE_BIG_MOTOR(200, 20);
        }
    } else {
        g_RideTripFrames = 0;
    }
    if (g_RideSpeed >= 5) {
        g_RideSpeed -= 4;
    } else {
        g_RideSpeed = 0;
        if (g_RideControlLockTimer < -30 &&
            g_ScriptGlobals.vars.levelEnd == 0 && g_RideRestartTimer == 0) {
            RIDE_RESTART_OR_FAIL();
        }
    }
}

static inline void RidePlayerJumpUpdate(void) {
    g_RideJumpHeight = g_RideJumpAmplitude * SINE(g_RideJumpPhase);
    if (!g_RideConfig->isBeast) {
        g_RideJumpPhase += 0x40 + ((g_RideMaxSpeed - g_RideSpeed) >> 3);
    } else {
        g_RideJumpPhase += 0x40 + (g_RideMaxSpeed >> 3);
    }
    if (g_RideLandSoundPlayed == 0 && g_RideJumpPhase >= 0x6A5) {
        g_RideLandSoundPlayed = 1;
        SfxPlayVoice(SOUND_RIDE_LAND, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                     SFX_NOT_POSITIONAL);
    }
    if (g_RideJumpPhase >= 0x800) {
        g_RideJumpPhase -= 0x800;
        if (!g_RideConfig->isBeast) {
            g_RideJumpAmplitude >>= 1;
        } else {
            g_RideJumpAmplitude = 0;
        }
    }
}

// Also advances g_RideBobPhase.
static inline void RidePlayerPoseSet(EntityData* data) {
    data->pathState.x = FIXED(g_RideViewOrigin[0]);
    data->pathState.y =
        FIXED(g_RideViewOrigin[1] - 160 + g_RideConfig->playerOffsetY) -
        g_RideJumpHeight;
    data->pathState.z = FIXED(g_RideViewOrigin[2] + g_RideExitOffsetZ);
    g_RideBobPhase = (g_RideBobPhase + 0x80) & 0xFFF;
    data->props.rot[0].angle = g_RideConfig->playerPitch;
    data->props.rot[1].angle = 0x800;
    data->props.rot[2].angle = g_RideSteer + g_RideKnockSteer;
}

static inline s32 RidePlayerStepSound(void) {
    switch (RngNext() & 3) {
    case 0:
        return SOUND_RIDE_BEAST_STEP_1;

    case 1:
        return SOUND_RIDE_BEAST_STEP_2;

    case 2:
        return SOUND_RIDE_BEAST_STEP_3;

    default:
        return SOUND_RIDE_BEAST_STEP_4;
    }
}

static inline void RidePlayerStepParticleSpawn(EntityPoint* point) {
    Particle* node = ParticleCreate(0);

    if (node != NULL) {
        SpriteInit(node->sprite, SHEET_SMOKE_PUFF);
        node->color.c.r = 64;
        node->color.c.g = 64;
        node->color.c.b = 64;
        node->rotX = 0x400;
        node->velZ = -g_RideSpeed << 10;
        node->velX = g_RideSteer << 9;
        node->sprite->scale = 179;
        node->x = point->pos[0];
        node->y = point->pos[1] - FIXED(10);
        node->z = point->pos[2];
    }
}

static inline void RideBeastFinishApproach(EntityData* data) {
    data->props.rot[2].angle = 0;
    g_RideSpeed = g_RideConfig->baseSpeed;
    g_RideSteer = 0;
    g_RideYaw = 0;
    g_RideKnockSteer = 0;
    g_RidePosition[0] += (g_RideFinishPosition[0] - g_RidePosition[0]) >> 4;
    g_RidePosition[2] += (g_RideFinishPosition[2] - g_RidePosition[2]) >> 4;
}

// The view closes on the enemy while the bike drops back out of it; then the
// level is won.
static inline void RideBikeFinishUpdate(Entity* ent, EntityData* data) {
    data->props.flags &= ~PROPS_COLLIDABLE;
    g_RideExitOffsetZ -= g_RideMaxSpeed >> 3;
    g_RidePosition[0] += (g_RideEnemyPosition[0] - g_RidePosition[0]) >> 4;
    g_RidePosition[2] += (g_RideEnemyPosition[2] - g_RidePosition[2]) >> 4;
    if (g_RideExitOffsetZ < -3500) {
        EntityPartsHideAll(ent);
    }
    if (ABS(g_RideEnemyPosition[2] - g_RidePosition[2]) < 16 ||
        g_RideEnemyHits < -5150) {
        if (g_ScriptGlobals.vars.levelEnd == 0) {
            RideLevelWin();
        }
    }
}

static inline void RideWorldWrap(void) {
    if (g_RidePosition[0] > 0x7FFF) {
        RideWorldShiftX(-0x8000);
    } else if (g_RidePosition[0] < 0) {
        RideWorldShiftX(0x8000);
    }
    if (g_RidePosition[2] > 0x7FFF) {
        RideWorldShiftZ(-0x8000);
    } else if (g_RidePosition[2] < 0) {
        RideWorldShiftZ(0x8000);
    }
}

static inline void RidePlayerWreckStart(Entity* ent, EntityData* data) {
    g_ScriptGlobals.vars.lives--;
    if (g_RideConfig == &s_RideConfigLevel6) {
        ENTITY_SET_CLIP(data, RIDE_BIKE_CLIP_WRECKED);
    }
    g_RideCrashTimer = 1;
    g_RideJumpAmplitude = 220;
    g_RideJumpPhase = 0x400;
    EntityPartSwap(ent, -1, RIDE_BIKE_PART_BODY);
    EntityPartSwap(ent, -1, RIDE_BIKE_PART_LEFT_POD);
    EntityPartSwap(ent, -1, RIDE_BIKE_PART_RIGHT_POD);
}

static inline void RideBackgroundScroll(void) {
    s32 scroll = (g_RideSteer + g_RideKnockSteer) >> 5;

    g_ScriptGlobals.vars.bgLayers[1].originX += scroll;
    g_ScriptGlobals.vars.bgLayers[1].originY = g_RideConfig->bgOriginY;
    g_ScriptGlobals.vars.bgLayers[0].originX += scroll;
    g_ScriptGlobals.vars.bgLayers[0].originY = g_RideConfig->bgOriginY;
}

static inline void RideShakeUpdate(EntityData* data) {
    if (g_RideShakeTimer != 0) {
        g_RideShakeTimer--;
        g_RidePosition[1] = 0x40 - (RngNext() & 0x7F);
        data->pathState.y += g_RidePosition[1] << 10;
        g_ScriptGlobals.vars.bgLayers[0].originY += g_RidePosition[1] >> 5;
    } else {
        g_RidePosition[1] = 0;
    }
}

static inline void RidePlayerClipUpdate(EntityData* data, s32 action) {
    if (!g_RideConfig->isBeast) {
        if ((g_RideLastAction != action && g_RideContactAction != 0) ||
            (data->animFlags & ANIM_ENDED)) {
            ENTITY_SET_CLIP(
                data, g_RideConfig
                          ->playerClips[data->props.clipRequest * 8 + action]);
        }
    } else {
        if (data->props.clipRequest == RIDE_BEAST_CLIP_JUMP_TOP ||
            data->props.clipRequest == RIDE_BEAST_CLIP_RUN_JUMP_TOP) {
            if (g_RideYellPlayed == 0) {
                SfxPlayVoice(
                    (RngNext() & 1) ? SOUND_RIDE_WEX_YEEHAW
                                    : SOUND_RIDE_WEX_GIDDYUP,
                    SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
                g_RideYellPlayed = 1;
            }
        } else {
            g_RideYellPlayed = 0;
        }
        if ((data->animFlags & ANIM_ENDED) &&
            (data->props.clipRequest != RIDE_BEAST_CLIP_DEAD ||
             data->props.hitPoints > 0)) {
            if (data->props.clipRequest == RIDE_BEAST_CLIP_BITE) {
                ENTITY_SET_CLIP(data, 20);
                SfxPlayVoice(
                    (RngNext() & 1) ? SOUND_RIDE_WEX_YEAH
                                    : SOUND_RIDE_WEX_LATER,
                    SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
            }
            if (data->props.clipRequest == RIDE_BEAST_CLIP_DEATH) {
                SfxPlayVoice(SOUND_RIDE_BEAST_STEP_4, SFX_VOLUME_FULL,
                             SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
            }
            ENTITY_SET_CLIP(
                data, g_RideConfig
                          ->playerClips[data->props.clipRequest * 8 + action]);
        }
    }
}

static inline void RideHeadingUpdate(void) {
    g_RideHeading =
        (g_RideHeading - ((g_RideSteer + g_RideKnockSteer) >> 4)) & 0xFFF;
    g_RideHeadingSin = SINE(g_RideHeading);
    g_RideHeadingCos = SINE((g_RideHeading + 0x400) & 0xFFF);
    if (ABS(g_RideKnockSteer) > 0x10) {
        g_RideKnockSteer -= g_RideKnockSteer >> 3;
    } else {
        g_RideKnockSteer = 0;
    }
}

static inline void RideViewMatrixUpdate(void) {
    s32 sinCos;
    s32 cosine;
    s32 sine;

    g_RideViewMatrix.t[0] = g_RideViewOrigin[0];
    g_RideViewMatrix.t[1] = g_RideViewOrigin[1];
    g_RideViewMatrix.t[2] = g_RideViewOrigin[2];
    sinCos = g_SinCosTable[-g_RideHeading & 0xFFF];
    g_RideViewMatrix.m[1][0] = 0;
    g_RideViewMatrix.m[0][1] = 0;
    g_RideViewMatrix.m[1][1] = 0x1000;
    g_RideViewMatrix.m[2][1] = 0;
    g_RideViewMatrix.m[1][2] = 0;
    cosine = (sinCos << 16) >> 16;
    sine = sinCos >> 16;
    g_RideViewMatrix.m[0][0] = cosine;
    g_RideViewMatrix.m[2][0] = -sine;
    g_RideViewMatrix.m[0][2] = sine;
    g_RideViewMatrix.m[2][2] = cosine;
    gte_SetRotMatrix(&g_RideViewMatrix);
    gte_SetTransMatrix(&g_RideViewMatrix);
}

static inline void RidePickupKindChoose(void) {
    if (g_RideConfig == &s_RideConfigLevel13 && g_RideSpeed == g_RideMaxSpeed &&
        g_ScriptGlobals.vars.homingAmmo < 2 && (RngNext() & 0xFFF) >= 0xF3D) {
        g_RidePickupKind = RIDE_PICKUP_HOMING;
    } else if (
        (RngNext() & 0xFFF) >= 0xF3D && g_ScriptGlobals.vars.homingAmmo < 2 &&
        g_RideHomingShotCount < 3) {
        g_RidePickupKind = RIDE_PICKUP_HOMING;
    } else if (g_ScriptGlobals.vars.missileAmmo < 2) {
        g_RidePickupKind = RIDE_PICKUP_MISSILE;
    }
}

static inline void RidePlayerMirrorUpdate(Entity* ent, EntityData* data) {
    data->pathState.x = FIXED(g_RideViewOrigin[0]);
    data->pathState.y = FIXED(g_RideViewOrigin[1] - 70) + g_RideJumpHeight;
    data->pathState.z = FIXED(g_RideViewOrigin[2] + g_RideExitOffsetZ);
    data->props.rot[0].angle = g_RideJumpHeight >> 13;
    data->props.rot[1].angle = 0x800;
    if (!g_RideConfig->isBeast) {
        data->pathState.y -= g_SinCosTable[g_RideBobPhase] >> 13;
        data->props.rot[1].angle -= g_RideYaw;
        if (g_RideCrashTimer != 0) {
            data->flags.half[0] |= ENTITY_HIDDEN;
        }
        if (g_RideRightDamage == 3) {
            EntityPartSwap(ent, -1, RIDE_BIKE_PART_MIRROR_RIGHT_POD);
        }
        if (g_RideLeftDamage == 3) {
            EntityPartSwap(ent, -1, RIDE_BIKE_PART_MIRROR_LEFT_POD);
        }
        if (g_RideWreckTimer != 0) {
            EntityPartSwap(ent, -1, RIDE_BIKE_PART_MIRROR_BODY);
        }
    }
}

// Main script of the player (WEX) and of its reflection (BOAT). For the player:
// restart, pad motors, crash and wreck, steering, speed, missiles, jumps and
// the end of the level; then the world around him: the view matrix, obstacles,
// particles and pickup. `action` picks the clip: 1 and 2 steer, 3 is in the
// air, 4 and 5 bounce off an obstacle, 6 is the beast running.
void RidePlayerUpdate(ScriptCtx* ctx) {
    s32 pos[4];
    s32 vel[4];
    Entity* ent;
    EntityData* data;
    Particle* node;
    EntityPoint* point;
    RideMissile* missile;
    s32 action;
    // i and j each hold several values: the sound id never crosses a call,
    // yet the ROM keeps it in j's $s2.
    s32 i;
    s32 j;

    ent = ctx->entity;
    data = ent->data;
    if (data->classId == ACTOR_CLASS_WEX) {
        if (data->props.hitPoints >= 1000) {
            data->props.hitPoints = 999;
        }
        if (!g_RideConfig->isBeast && g_RideConfig != &s_RideConfigLevel3) {
            data->props.hitPoints =
                999 - (g_RideLeftDamage + g_RideRightDamage) * 166;
        }
        HudCounterUpdate(
            g_RideLivesDigits,
            g_ScriptGlobals.vars.lives - (g_ScriptGlobals.vars.lives != 0), 5);
        HudGaugeUpdate(&g_RidePlayerGauge, data->props.hitPoints);
        if (g_RideRestartTimer > 0 &&
            g_ScriptGlobals.vars.irisRequest == IRIS_NONE) {
            g_RideRestartTimer++;
            if (g_RideRestartTimer >= 51) {
                if (g_RideHelpActor != NULL) {
                    data = g_RideHelpActor->data;
                    data->flags.half[0] |= ENTITY_REMOVE;
                    data = g_RidePlayer->data;
                }
                SfxVoicesStop();
                RideReset();
                g_ScriptGlobals.vars.irisRequest = IRIS_OPEN;
                g_RideRestartTimer = 0;
            }
        }
        action = 0;
        RideMotorsUpdate();
        RidePlayerBurnUpdate(ent, data);
        if (data->props.hitPoints <= 0 && g_RideConfig == &s_RideConfigLevel3) {
            g_RideBurnTimer = 0;
            g_RideLeftDamage = 3;
            g_RideRightDamage = 3;
        }
        if (g_RideCrashTimer != 0) {
            EntityApplyDamage(data, -data->props.hitPoints);
            g_RideSteer = 0;
            g_RideYaw = 0;
            g_RideKnockSteer = 0;
            data->props.rot[2].angle = 0;
            if (g_RideWreckTimer == 0) {
                data->props.rot[1].angle +=
                    (0x800 - data->props.rot[1].angle) >> 3;
                g_RidePosition[0] +=
                    (g_RideCrashPosition[0] - g_RidePosition[0]) >> 2;
                g_RidePosition[2] +=
                    (g_RideCrashPosition[2] - g_RidePosition[2]) >> 2;
                pos[0] = ent->matrix.t[0];
                pos[1] = ent->matrix.t[1] - FIXED(10);
                g_RideCrashTimer++;
                pos[2] = ent->matrix.t[2] - FIXED(71);
                vel[0] = FIXED(RngRange(-2, 2));
                vel[1] = FIXED(RngRange(-1, -4));
                vel[2] = FIXED(RngRange(-1, -4));
                node = ParticleSpawn(7, pos, vel, 0);
                if (node != NULL) {
                    node->color.c.r = 48;
                    node->color.c.g = 48;
                    node->color.c.b = 48;
                    node->scaleStep = -2;
                    node->sprite->scale = RngRange(20, 25);
                }
                if (data->props.rot[0].angle < 0x3FC) {
                    if (data->props.rot[0].angle < 0x2BC) {
                        pos[0] = 0;
                        pos[1] = FIXED(160);
                        pos[2] = 0;
                        RideExplosionSpawn(ent, pos);
                        g_RideShakeTimer = 10;
                    }
                    data->pathState.y +=
                        (g_RideCrashViewPosition[1] - data->pathState.y) >> 2;
                    data->pathState.z +=
                        (g_RideCrashViewPosition[2] - data->pathState.z) >> 2;
                    data->props.rot[0].angle +=
                        (0x400 - data->props.rot[0].angle) >> 2;
                } else {
                    RidePlayerCrashFall(data);
                }
            } else {
                RidePlayerWreckMove(data);
                g_RideJumpPhase += 0x5C;
                if (g_RideJumpPhase >= 0x800) {
                    if (g_RideConfig == &s_RideConfigLevel6) {
                        vel[0] = 0;
                        vel[1] = 0;
                        vel[2] = 0;
                        pos[0] = data->pathState.x;
                        pos[1] = data->pathState.y + FIXED(100);
                        pos[2] = data->pathState.z;
                        node = ParticleSpawn(
                            9, pos, vel, PARTICLE_LOOP | PARTICLE_NO_LIFE);
                        if (node != NULL) {
                            node->update = RideParticleUpdate;
                            node->color.c.r = 84;
                            node->color.c.g = 84;
                            node->color.c.b = 148;
                            node->color.c.step[0] = -4;
                            node->color.c.step[1] = -4;
                            node->color.c.step[2] = -10;
                            node->rotX = 0x400;
                            node->scaleStep = 2;
                            node->rotY = -(s16)g_RideHeading;
                            node->sprite->scale = 25;
                        }
                    }
                    RidePlayerWreckBounce(data);
                }
            }
        } else {
            if (g_ScriptGlobals.vars.levelEnd == 0) {
                RidePlayerVoiceUpdate();
            }
            if (data->props.hitPoints == 0 && g_RideConfig->isBeast == 1) {
                RideBeastDeathUpdate(data);
            }
            if (g_RideWreckTimer == 0) {
                RidePlayerSteerUpdate();
                if (g_Pads[0].leftX > 0 && g_RideEnemyHits > 0) {
                    action = 2;
                } else if (g_Pads[0].leftX < 0 && g_RideEnemyHits > 0) {
                    action = 1;
                } else if (ABS(g_RideSteer) >= 5) {
                    g_RideSteer -= g_RideSteer >> 2;
                } else {
                    g_RideSteer = 0;
                }
                if ((data->props.clipRequest >= RIDE_BEAST_CLIP_TRIP &&
                     data->props.clipRequest <= RIDE_BEAST_CLIP_GET_UP) ||
                    data->props.hitPoints <= 0) {
                    g_RideControlLockTimer = 5;
                }
                if (g_RideControlLockTimer == 0 &&
                    ((g_Pads[0].defaultButtons & BUTTON_CROSS) ||
                     g_Pads[0].rightY < 0) &&
                    g_RideEnemyHits > 0) {
                    if (g_RideConfig->isBeast == 1) {
                        action = 6;
                    } else if (g_RideSpeed == g_RideConfig->baseSpeed &&
                               g_RideBigMotorLevel < 101) {
                        g_RideBigMotorLevel = 100;
                        g_RideBigMotorTimer = 10;
                    }
                    RidePlayerSpeedUp();
                } else {
                    if (g_RideControlLockTimer != 0) {
                        g_RideControlLockTimer--;
                    }
                    if (g_RideConfig->isBeast == 1) {
                        action = 0;
                        RideBeastTripUpdate(data);
                    }
                    if (g_RideEnemyHits > 0) {
                        RidePlayerCoast();
                    }
                }
                if (g_RideEnemyHits > 0) {
                    if (g_RideConfig->hasMissiles == 1) {
                        if (!(g_Pads[0].defaultButtons &
                              (BUTTON_SQUARE | BUTTON_R3))) {
                            g_RideFireHeld = 0;
                        } else if (g_ScriptGlobals.vars.missileAmmo > 0 ||
                                   g_ScriptGlobals.vars.homingAmmo > 0) {
                            g_RideFireHeld = 1;
                            if (g_RideJumpAmplitude < 50) {
                                i = -1;
                                if (g_RideMissiles[0].state ==
                                        RIDE_MISSILE_FREE &&
                                    (g_RideMissiles[1].state ==
                                         RIDE_MISSILE_FREE ||
                                     g_RideMissiles[1].state ==
                                         RIDE_MISSILE_FLYING)) {
                                    i = 0;
                                } else if (g_RideMissiles[1].state ==
                                               RIDE_MISSILE_FREE &&
                                           (g_RideMissiles[0].state ==
                                                RIDE_MISSILE_FREE ||
                                            g_RideMissiles[0].state ==
                                                RIDE_MISSILE_FLYING)) {
                                    i = 1;
                                }
                                if (i >= 0) {
                                    RideMissileCreate(ctx, i);
                                }
                            }
                        } else if (g_RideFireHeld == 0) {
                            SfxPlayVoice(SOUND_RIDE_NO_AMMO, SFX_VOLUME_FULL,
                                         SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
                            g_RideFireHeld = 1;
                        }
                    } else {
                        if (g_RideJumpAmplitude != 0) {
                            switch (data->props.clipRequest) {
                            case RIDE_BEAST_CLIP_JUMP_RISE:
                            case RIDE_BEAST_CLIP_RUN_JUMP_RISE:
                                if (g_RideJumpPhase < 0x470) {
                                    action = 3;
                                }
                                break;
                            case RIDE_BEAST_CLIP_JUMP_FALL:
                            case RIDE_BEAST_CLIP_RUN_JUMP_FALL:
                                if (g_RideJumpPhase < 0x800) {
                                    action = 3;
                                }
                                break;
                            }
                        } else if (data->props.clipRequest ==
                                       RIDE_BEAST_CLIP_JUMP_FALL ||
                                   data->props.clipRequest ==
                                       RIDE_BEAST_CLIP_RUN_JUMP_FALL) {
                            RIDE_SMALL_MOTOR(200, 5);
                            RIDE_BIG_MOTOR(200, 5);
                            SfxPlayVoice(
                                SOUND_RIDE_BEAST_STOMP, SFX_VOLUME_FULL,
                                SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
                        }
                        RideBeastJumpStart(data);
                    }
                }
                if (!g_RideConfig->isBeast) {
                    pos[0] = -66 - (g_RideYaw >> 5);
                    pos[1] = (ABS(g_RideYaw) >> 8) + 1;
                    pos[2] = pos[1] * 2 - 162;
                    if (g_RideLeftDamage < 3) {
                        RidePlayerExhaustSpawn(ent, pos);
                        if (g_RideConfig->hasPlayerMirror == 1) {
                            pos[0] += g_RideSteer >> 4;
                            RideSpraySpawn(ent, pos,
                                           (g_RideSteer >= -0xFF
                                                ? (g_RideSteer + 0xFF) >> 3
                                                : 0) >>
                                               (g_RideJumpHeight >> 14));
                        }
                    } else {
                        VectorRotateY(pos, -g_RideYaw);
                        RideSparksSpawn(ent, pos, 1, -1);
                        pos[1] = (ABS(g_RideYaw) >> 8) + 1;
                        pos[2] = pos[1] * 2 - 162;
                    }
                    pos[0] = 66 - (g_RideYaw >> 5);
                    if (g_RideRightDamage < 3) {
                        RidePlayerExhaustSpawn(ent, pos);
                        if (g_RideConfig->hasPlayerMirror == 1) {
                            pos[0] += g_RideSteer >> 4;
                            RideSpraySpawn(ent, pos,
                                           (g_RideSteer < 0x100
                                                ? -((g_RideSteer - 0xFF) >> 3)
                                                : 0) >>
                                               (g_RideJumpHeight >> 14));
                        }
                    } else {
                        VectorRotateY(pos, -g_RideYaw);
                        RideSparksSpawn(ent, pos, 0, -1);
                    }
                }
            } else if (g_RideConfig->isBeast == 1) {
                RideBeastStopUpdate(data);
            }
            if (g_RideJumpAmplitude < 40) {
                g_RideJumpHeight = 0;
                g_RideJumpAmplitude = 0;
            } else {
                if (g_RideContactAction != 0 && !g_RideConfig->isBeast) {
                    action = g_RideContactAction;
                }
                RidePlayerJumpUpdate();
            }
            if (ABS(g_RideSteer) > 0x40 &&
                (g_RideMaxSpeed >> 1) < g_RideSpeed) {
                g_RideYaw += (g_RideSteer * 2 - g_RideYaw) >> 4;
            } else {
                g_RideYaw -= g_RideYaw >> 3;
            }
            RidePlayerPoseSet(data);
            if (!g_RideConfig->isBeast) {
                data->pathState.y += g_SinCosTable[g_RideBobPhase] >> 13;
                data->props.rot[0].angle += g_RideJumpHeight >> 12;
                data->props.rot[1].angle -= g_RideYaw;
            } else {
                for (i = 0, point = data->points;
                     i < data->boxCounts[BOX_POINTS]; i++, point++) {
                    if (point->id == POINT_RIDE_BEAST_STEP_A ||
                        point->id == POINT_RIDE_BEAST_STEP_B) {
                        if (data->props.clipRequest == RIDE_BEAST_CLIP_RUN) {
                            RIDE_SMALL_MOTOR(200, 2);
                            RIDE_BIG_MOTOR(200, 2);
                        }
                        j = RidePlayerStepSound();
                        SfxPlayVoice(j, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                                     SFX_NOT_POSITIONAL);
                        RidePlayerStepParticleSpawn(point);
                    }
                }
            }
            if (g_RideEnemyHits <= 0) {
                if (g_RideConfig->isBeast == 1) {
                    RideBeastFinishApproach(data);
                    if (ABS(g_RideFinishPosition[0] - g_RidePosition[0]) < 64) {
                        if (ABS(g_RideFinishPosition[2] - g_RidePosition[2]) <
                            64) {
                            if (!(data->props.clipRequest >= 14 &&
                                  data->props.clipRequest <=
                                      RIDE_BEAST_CLIP_EAT)) {
                                ENTITY_SET_CLIP(data, RIDE_BEAST_CLIP_EAT);
                            }
                            if ((data->animFlags & ANIM_ENDED) &&
                                data->props.clipRequest ==
                                    RIDE_BEAST_CLIP_EAT) {
                                SfxPlayVoice(
                                    SOUND_RIDE_BEAST_EAT, SFX_VOLUME_FULL,
                                    SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
                            }
                            if (g_RideConfig->isBeast == 1 &&
                                data->props.clipRequest ==
                                    RIDE_BEAST_CLIP_EAT &&
                                (data->animTime >> 8) == 15) {
                                pos[0] = ent->matrix.t[0];
                                pos[1] = ent->matrix.t[1];
                                pos[2] = ent->matrix.t[2];
                                for (i = 0; i < 12; i++) {
                                    vel[0] = FIXED(RngRange(-15, 15));
                                    vel[1] = FIXED(RngRange(-66, 0));
                                    vel[2] = FIXED(RngRange(-15, 15));
                                    node =
                                        ParticleSpawn(SHEET_BURST, pos, vel, 0);
                                    if (node != NULL) {
                                        node->color.c.g = 70;
                                        node->accelY = 0x3000;
                                        node->color.c.r = 0;
                                        node->color.c.b = 0;
                                        node->sprite->scale = 25;
                                    }
                                }
                            }
                            if (g_RideEnemyHits < -5200 &&
                                g_ScriptGlobals.vars.levelEnd == 0) {
                                RideLevelWin();
                            }
                        }
                    }
                } else {
                    RideBikeFinishUpdate(ent, data);
                }
            } else {
                g_RidePosition[0] += (g_RideHeadingSin * g_RideSpeed) >> 12;
                g_RidePosition[2] += (g_RideHeadingCos * g_RideSpeed) >> 12;
            }
            RideWorldWrap();
            if (g_RideLeftDamage == 3 && g_RideRightDamage == 3 &&
                g_RideCrashTimer == 0) {
                if (g_RideWreckTimer == 0) {
                    g_RideWreckTimer = 60;
                } else if (g_RideWreckTimer == 2) {
                    RidePlayerWreckStart(ent, data);
                    pos[0] = 0;
                    pos[1] = 0;
                    pos[2] = 0;
                    RideExplosionSpawn(ent, pos);
                    g_RideShakeTimer = 10;
                    if (g_RideConfig == &s_RideConfigLevel3) {
                        SfxPlayVoice(SOUND_RIDE_BURN_TORTURE, SFX_VOLUME_FULL,
                                     SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
                    }
                }
            }
            if (g_RideWreckTimer >= 2) {
                g_RideWreckTimer--;
            }
            RideBackgroundScroll();
        }
        RideShakeUpdate(data);
        RidePlayerClipUpdate(data, action);
        g_RideLastAction = action;
        RideHeadingUpdate();
        RideViewMatrixUpdate();
        RideObstaclesUpdate();
        if (g_RideConfig->hasLensFlare == 1) {
            RideLensFlareUpdate();
        }
        if (g_RideConfig->hasStars == 1) {
            RideStarsUpdate();
        }
        D_80077A28 += g_RideSpeed;
        if (g_RideConfig->hasParticles == 1) {
            RideParticlesSpawn();
        } else if (g_RideConfig->isBeast == 1) {
            RideObstacleShadowsUpdate();
        }
        for (j = 0, missile = g_RideMissiles; j < 2; j++, missile++) {
            for (i = 0; i < 20; i++) {
                node = missile->trail[i];
                if (node != NULL && (node->sprite->framePos >> 8) ==
                                        node->sprite->sheet->frameCount - 1) {
                    ParticleFree(node);
                    missile->trail[i] = NULL;
                }
            }
        }
        if (!g_RideConfig->isBeast &&
            (g_RidePickup != NULL || (g_RidePickupKind == RIDE_PICKUP_NONE &&
                                      --g_RidePickupTimer < 0))) {
            if (g_RidePickupKind == RIDE_PICKUP_NONE) {
                g_RidePickupTimer = 10;
                RidePickupKindChoose();
                if (g_RidePickupKind != RIDE_PICKUP_NONE) {
                    RidePickupUpdate();
                }
            } else {
                RidePickupUpdate();
            }
        }
        if (g_RideContactCooldown != 0) {
            g_RideContactCooldown++;
            if (g_RideContactCooldown == 10) {
                g_RideContactCooldown = 0;
            }
        }
        g_RideObstacleCursor = 0;
    } else {
        RidePlayerMirrorUpdate(ent, data);
    }
    g_RideContactAction = 0;
}

// Where the beast stops at the end: 400 units short of the enemy.
static inline void RideFinishPositionSet(void) {
    g_RideFinishPosition[0] =
        g_RideEnemyPosition[0] - ((g_RideHeadingSin * 400) >> 12);
    g_RideFinishPosition[2] =
        g_RideEnemyPosition[2] - ((g_RideHeadingCos * 400) >> 12);
}

static inline void RidePlayerContactEnemy(
    EntityData* data, EntityData* otherData) {
    if (g_RideConfig->isBeast == 1) {
        if (otherData->props.clipRequest == RIDE_ENEMY_CLIP_ATTACK) {
            g_RideControlLockTimer = 30;
            ENTITY_SET_CLIP(data, RIDE_BEAST_CLIP_HURT);
            SfxPlayVoice(SOUND_RIDE_WEX_TRIP_1, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                         SFX_NOT_POSITIONAL);
            RIDE_SMALL_MOTOR(200, 3);
            RIDE_BIG_MOTOR(200, 3);
            EntityApplyDamage(data, -150);
            if (data->props.hitPoints == 0) {
                ENTITY_SET_CLIP(data, RIDE_BEAST_CLIP_TRIP);
                SfxPlayVoice(SOUND_RIDE_BEAST_TRIP, SFX_VOLUME_FULL,
                             SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
            }
        } else {
            SfxPlayVoice(SOUND_RIDE_BEAST_BITE, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                         SFX_NOT_POSITIONAL);
            SfxPlayVoice(SOUND_RIDE_LEVEL9_ENEMY_OUCH, SFX_VOLUME_FULL,
                         SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
            ENTITY_SET_CLIP(data, RIDE_BEAST_CLIP_BITE);
            g_RideEnemyBoostTimer = 80;
            g_RideEnemyHits--;
            if (g_RideEnemyHits <= 0) {
                RideFinishPositionSet();
            }
        }
        RIDE_SMALL_MOTOR(0, 3);
        RIDE_BIG_MOTOR(255, 3);
    } else {
        g_RideEnemyBoostTimer = 20;
    }
}

static inline void RideBikeLaunch(EntityData* otherData, s16 kind) {
    s16 launchKind;

    // g_RideJumpHeight is 20.12, so this and the 20 of RidePlayerContact
    // only pass on the ground.
    if (g_RideJumpHeight < 40 && g_RideBurnTimer < 30 &&
        (g_RideConfig != &s_RideConfigLevel3 ||
         kind != RIDE_OBSTACLE_DESTROYED)) {
        RIDE_SMALL_MOTOR(200, 3);
        RIDE_BIG_MOTOR(200, 3);
        g_RideJumpPhase = 0;
        g_RideJumpAmplitude = g_RideSpeed >> 1;
        if (g_RideJumpAmplitude >= 51) {
            g_RideLandSoundPlayed = 0;
            g_RideContactAction = 3;
            SfxPlayVoice(SOUND_RIDE_SWING, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                         SFX_NOT_POSITIONAL);
            launchKind =
                g_RideObstacleKinds[otherData->unk160[RIDE_OBSTACLE_VAR_INDEX]];
            // Always one of the low kinds here: the last sound never plays.
            if (launchKind == RIDE_OBSTACLE_LOW_A) {
                SfxPlayVoice(SOUND_RIDE_HIT_ROCK, SFX_VOLUME_FULL,
                             SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
            } else if (launchKind == RIDE_OBSTACLE_LOW_B) {
                SfxPlayVoice(SOUND_RIDE_BIKE_HIT_1, SFX_VOLUME_FULL,
                             SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
            } else {
                SfxPlayVoice(SOUND_RIDE_BIKE_HIT_2, SFX_VOLUME_FULL,
                             SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
            }
        }
    }
}

static inline void RideBeastTrip(EntityData* data) {
    EntityApplyDamage(data, -150);
    g_RideControlLockTimer = 60;
    ENTITY_SET_CLIP(data, RIDE_BEAST_CLIP_TRIP);
    RIDE_SMALL_MOTOR(200, 3);
    RIDE_BIG_MOTOR(200, 3);
    SfxPlayVoice(SOUND_RIDE_TUMBLEWEED, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                 SFX_NOT_POSITIONAL);
    //! @bug Tests the whole word where the other sounds test bit 0:
    //! WEX_TRIP_2 almost never plays.
    SfxPlayVoice(RngNext() != 0 ? SOUND_RIDE_WEX_TRIP_1 : SOUND_RIDE_WEX_TRIP_2,
                 SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
    SfxPlayVoice(SOUND_RIDE_BEAST_TRIP, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                 SFX_NOT_POSITIONAL);
}

static inline void RideSideHitSoundPlay(void) {
    switch (RngNext() & 3) {
    case 0:
        SfxPlayVoice(SOUND_RIDE_SIDE_HIT_1, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                     SFX_NOT_POSITIONAL);
        break;

    case 1:
        SfxPlayVoice(SOUND_RIDE_SIDE_HIT_2, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                     SFX_NOT_POSITIONAL);
        break;

    case 2:
        SfxPlayVoice(SOUND_RIDE_SIDE_HIT_3, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                     SFX_NOT_POSITIONAL);
        break;

    case 3:
        SfxPlayVoice(SOUND_RIDE_SIDE_HIT_4, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                     SFX_NOT_POSITIONAL);
        break;
    }
}

static inline void RideBeastHitObstacle(EntityData* data, s32 index) {
    if (g_RideEnemyHits > 0) {
        g_RideLastObstacle = index;
        RIDE_SMALL_MOTOR(255, 3);
        RIDE_BIG_MOTOR(255, 3);
        SfxPlayVoice(SOUND_RIDE_CACTUS_HIT, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                     SFX_NOT_POSITIONAL);
        SfxPlayVoice(
            //! @bug As in RideBeastTrip, the whole word instead of bit 0.
            RngNext() != 0 ? SOUND_RIDE_WEX_TRIP_1 : SOUND_RIDE_WEX_TRIP_2,
            SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
        if (g_RideControlLockTimer == 0) {
            EntityApplyDamage(data, -150);
            g_RideControlLockTimer = 60;
            ENTITY_SET_CLIP(data, RIDE_BEAST_CLIP_TRIP);
            SfxPlayVoice(SOUND_RIDE_BEAST_TRIP, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                         SFX_NOT_POSITIONAL);
        }
    }
}

// Panned to the side of the obstacle, `dx` being the player's x less its own.
static inline void RideObstacleContactSoundPlay(s32 dx) {
    s32 pan;

    if (g_RideConfig == &s_RideConfigLevel3) {
        pan = 0x70;
        if (dx > 0) {
            pan = 0x10;
        }
        SfxPlayVoice(
            SOUND_RIDE_WOOSH_2, SFX_VOLUME_FULL, pan, SFX_NOT_POSITIONAL);
    } else if (g_RideConfig == &s_RideConfigLevel6) {
        pan = 0x70;
        if (dx > 0) {
            pan = 0x10;
        }
        SfxPlayVoice(
            SOUND_RIDE_WOOSH_3, SFX_VOLUME_FULL, pan, SFX_NOT_POSITIONAL);
    } else if (g_RideConfig == &s_RideConfigLevel13) {
        pan = 0x70;
        if (dx > 0) {
            pan = 0x10;
        }
        SfxPlayVoice(
            SOUND_RIDE_WOOSH_1, SFX_VOLUME_FULL, pan, SFX_NOT_POSITIONAL);
    }
}

// The player's attack box touches the enemy or an obstacle. The enemy: the
// beast hits it or is hit. The low obstacles launch a bike and LOW_A trips the
// beast; the others burn (level 3), crash or damage a bike and stop
// the beast.
void RidePlayerContact(ScriptCtx* ctx) {
    s32 pos[3];
    s32 vel[3];
    Entity* ent;
    EntityData* data;
    Entity* other;
    EntityData* otherData;
    u8 boxType;
    s32 classId;
    s32 dx;
    s32 dist;
    s32 index;
    s16 kind;
    s32 i;
    Particle* node;

    ent = ctx->entity;
    data = ent->data;
    other = data->contact;
    boxType = data->contactBox->type;
    otherData = other->data;
    if (boxType == BOX_ATTACK && g_RideCrashTimer == 0 &&
        g_RideContactCooldown == 0) {
        classId = otherData->classId;
        g_RideContactCooldown = 1;
        dx = (data->pathState.x - otherData->pathState.x) >> 12;
        dist = ABS(dx);
        if (classId == ACTOR_CLASS_DBADDIE) {
            RidePlayerContactEnemy(data, otherData);
            return;
        }
        index = otherData->unk160[RIDE_OBSTACLE_VAR_INDEX];
        kind = g_RideObstacleKinds[index];
        if (kind == RIDE_OBSTACLE_LOW_A || kind == RIDE_OBSTACLE_LOW_B) {
            if (!g_RideConfig->isBeast) {
                RideBikeLaunch(otherData, kind);
            } else if (kind == RIDE_OBSTACLE_LOW_A && g_RideJumpHeight < 20 &&
                       g_RideEnemyHits > 0 && g_RideControlLockTimer == 0) {
                RideBeastTrip(data);
            }
        } else {
            if (g_RideConfig == &s_RideConfigLevel3) {
                if (dist < 120 && kind != RIDE_OBSTACLE_DESTROYED) {
                    g_RideBurnTimer = 100;
                }
            } else if (!g_RideConfig->isBeast) {
                if (dist < 250) {
                    if (g_RideSpeed >= 201 &&
                        (g_ScriptGlobals.vars.difficulty == DIFFICULTY_EASY
                             ? dist < 50
                             : dist < 120) &&
                        (g_RideJumpAmplitude == 0 ||
                         g_RideLastObstacle ==
                             otherData->unk160[RIDE_OBSTACLE_VAR_INDEX]) &&
                        g_RideEnemyHits > 0) {
                        g_RideLastObstacle =
                            otherData->unk160[RIDE_OBSTACLE_VAR_INDEX];
                        if (g_RideCrashTimer == 0) {
                            g_ScriptGlobals.vars.lives--;
                        }
                        RIDE_SMALL_MOTOR(255, 10);
                        RIDE_BIG_MOTOR(255, 10);
                        g_RideCrashTimer = 1;
                        g_RideCrashPosition[1] = dx;
                        g_RideCrashPosition[0] =
                            g_RideObstaclePositions[g_RideLastObstacle].vx +
                            (g_RideHeadingSin >> 3);
                        g_RideWreckTimer = 0;
                        g_RideCrashPosition[2] =
                            g_RideObstaclePositions[g_RideLastObstacle].vz +
                            (g_RideHeadingCos >> 3);
                        EntityPartSwap(ent, -1, RIDE_BIKE_PART_LEFT_POD);
                        EntityPartSwap(ent, -1, RIDE_BIKE_PART_RIGHT_POD);
                        EntityPartSwap(ent, RIDE_BIKE_PART_CRASHED_BODY,
                                       RIDE_BIKE_PART_BODY);
                        g_RideLeftDamage = 3;
                        g_RideRightDamage = 3;
                        SfxPlayVoice(SOUND_RIDE_TREE_HIT, SFX_VOLUME_FULL,
                                     SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
                        SfxPlayVoice(SOUND_RIDE_CRASH_TORTURE, SFX_VOLUME_FULL,
                                     SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
                        if (g_RideConfig == &s_RideConfigLevel13) {
                            //! @bug ActorCreate can return NULL (no free node
                            //! or heap); it is used unchecked.
                            //! @bug `ent` and `data` stay on the new actor, so
                            //! ENTITY_SET_CLIP below sets RIDE_BIKE_CLIP_HIT on
                            //! it and not on the player.
                            ent = ActorCreate(ACTOR_CLASS_DTREE, 0);
                            data = ent->data;
                            data->unk160[RIDE_OBSTACLE_VAR_INDEX] =
                                otherData->unk160[RIDE_OBSTACLE_VAR_INDEX];
                            data->unk160[RIDE_OBSTACLE_VAR_PART] = -1;
                            data->unk160[RIDE_OBSTACLE_VAR_HIT] = 2;
                            data->flags.half[0] |= ENTITY_NO_CULL;
                            data->props.flags &= ~PROPS_ON_PATH;
                            data->pathState.x = FIXED(
                                g_RideObstacleViewPositions
                                    [otherData->unk160[RIDE_OBSTACLE_VAR_INDEX]]
                                        .vx);
                            data->pathState.y = FIXED(
                                g_RideObstacleViewPositions
                                    [otherData->unk160[RIDE_OBSTACLE_VAR_INDEX]]
                                        .vy);
                            data->pathState.z = FIXED(
                                g_RideObstacleViewPositions
                                    [otherData->unk160[RIDE_OBSTACLE_VAR_INDEX]]
                                        .vz);
                            EntityPartsHideAll(ent);
                            EntityPartSwap(ent, 7, -1);
                        }
                    } else {
                        RIDE_SMALL_MOTOR(200, 3);
                        RIDE_BIG_MOTOR(200, 3);
                        pos[0] = 0;
                        pos[1] = 0;
                        pos[2] = 0;
                        RideSparksSpawn(ent, pos, dx < 0, 15);
                        RideSideHitSoundPlay();
                        if (dx < 0) {
                            g_RideContactAction = 5;
                            if (g_RideRightDamage < 2) {
                                g_RideRightDamage++;
                            } else if (g_RideRightDamage == 2) {
                                EntityPartSwap(
                                    ent, -1, RIDE_BIKE_PART_RIGHT_POD);
                                pos[0] = 20;
                                g_RideRightDamage++;
                                RideExplosionSpawn(ent, pos);
                                g_RideShakeTimer = 10;
                            }
                        } else {
                            g_RideContactAction = 4;
                            if (g_RideLeftDamage < 2) {
                                g_RideLeftDamage++;
                            } else if (g_RideLeftDamage == 2) {
                                EntityPartSwap(
                                    ent, -1, RIDE_BIKE_PART_LEFT_POD);
                                pos[0] = -20;
                                g_RideLeftDamage++;
                                RideExplosionSpawn(ent, pos);
                                g_RideShakeTimer = 10;
                            }
                        }
                        g_RideJumpAmplitude = 300 - dist;
                        g_RideJumpPhase = 0x200;
                        if (g_RideEnemyHits <= 0) {
                            dist = 0;
                        }
                        if (dist < 120) {
                            g_RideKnockSteer = (180 - dist) * 16;
                        } else {
                            g_RideKnockSteer = (250 - dist) * 8;
                        }
                        if (dx > 0) {
                            g_RideKnockSteer = -g_RideKnockSteer;
                        }
                        g_RideControlLockTimer = 10;
                    }
                    SfxPlayVoice(
                        RngNext() & 1 ? SOUND_RIDE_BARK_HIT_1
                                      : SOUND_RIDE_BARK_HIT_2,
                        SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
                    ENTITY_SET_CLIP(data, RIDE_BIKE_CLIP_HIT);
                }
            } else if (otherData->unk160[RIDE_OBSTACLE_VAR_HIT] != 0 ||
                       kind != RIDE_OBSTACLE_FALLEN) {
                if (kind == RIDE_OBSTACLE_GRUNT) {
                    RIDE_SMALL_MOTOR(50, 3);
                    RIDE_BIG_MOTOR(50, 3);
                    SfxPlayVoice(
                        RngNext() & 1 ? SOUND_RIDE_GRUNT_HIT_1
                                      : SOUND_RIDE_GRUNT_HIT_2,
                        SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
                    g_RideObstacleKinds[otherData
                                            ->unk160[RIDE_OBSTACLE_VAR_INDEX]] =
                        RIDE_OBSTACLE_SOLID_A;
                    otherData->flags.half[0] |= ENTITY_REMOVE;
                    pos[0] = other->matrix.t[0];
                    pos[1] = other->matrix.t[1];
                    g_RideGruntCount--;
                    pos[2] = other->matrix.t[2];
                    for (i = 0; i < 12; i++) {
                        vel[0] = FIXED(RngRange(-50, 50));
                        vel[1] = FIXED(RngRange(-32, 32));
                        vel[2] = FIXED(RngRange(-50, 50));
                        node = ParticleSpawn(SHEET_BURST, pos, vel, 0);
                        if (node != NULL) {
                            node->color.c.g = 150;
                            node->color.c.r = 0;
                            node->color.c.b = 0;
                            node->accelY = 0x4000;
                            node->sprite->scale = RngRange(2, 76);
                        }
                    }
                } else if (g_RideLastObstacle != index) {
                    RideBeastHitObstacle(data, index);
                    // `i` is reused for the index: it crosses the calls in $s1.
                    i = otherData->unk160[RIDE_OBSTACLE_VAR_INDEX];
                    if (g_RideObstacleKinds[i] < RIDE_OBSTACLE_LOW_A) {
                        g_RideObstacleKinds[i] = RIDE_OBSTACLE_PLAYER_HIT;
                    }
                }
            }
            if ((g_RideMaxSpeed >> 1) < g_RideSpeed) {
                RideObstacleContactSoundPlay(dx);
            }
        }
    }
}

// The next visible obstacle for an actor to show this frame, or -1.
s32 RideObstacleNextVisible(void) {
    s32 i;

    for (i = g_RideObstacleCursor; i < g_RideConfig->obstacleCount; i++) {
        if (g_RideObstacleVisibility[i] == RIDE_OBSTACLE_VISIBLE &&
            g_RideObstacleKinds[i] != RIDE_OBSTACLE_GRUNT) {
            g_RideObstacleCursor = i + 1;
            return i;
        }
    }
    g_RideObstacleCursor = i;
    return -1;
}

// The volume of a sound at view depth `z`.
//! @bug z is 20.12 and the 800 is not shifted: the sound is silent unless z is
//! below 0.
static inline s32 RideDepthVolume(s32 z) {
    if (z < 800) {
        return (((-z + 800) >> 12) * 0x1FFF) >> 12;
    } else {
        return 0;
    }
}

static inline void RideObstaclePlace(EntityData* data, s32 index) {
    data->pathState.x = FIXED(g_RideObstacleViewPositions[index].vx);
    data->pathState.y = FIXED(g_RideObstacleViewPositions[index].vy);
    data->pathState.z = FIXED(g_RideObstacleViewPositions[index].vz);
}

// Level 9: parts 0 and 1 far away, 2 nearer and 3 close to the player.
static inline void RideObstacleShowByDepth(Entity* ent, s32 z) {
    if (z > FIXED(6200)) {
        EntityPartSwap(ent, RIDE_LEVEL9_PART_CACTUS_FAR_A, -1);
        EntityPartSwap(ent, RIDE_LEVEL9_PART_CACTUS_FAR_B, -1);
    } else if (z <= -FIXED(1000)) {
        EntityPartSwap(ent, RIDE_LEVEL9_PART_CACTUS_NEAR, -1);
    } else {
        EntityPartSwap(ent, RIDE_LEVEL9_PART_CACTUS_MID, -1);
    }
}

static inline void RideObstacleLodUpdate(
    Entity* ent, EntityData* data, s32 index) {
    s16 kind = g_RideObstacleKinds[index];
    s32 part;

    if (kind < RIDE_OBSTACLE_LOW_A) {
        if (index == g_RideLastObstacle && g_RideCrashTimer >= 6) {
            part = RIDE_LEVEL6_PART_TRUNK;
            data->props.rot[1].angle = 0;
        } else if (data->pathState.z > FIXED(4000)) {
            part = g_RideObstacleKinds[index] * 3 + RIDE_LEVEL6_PART_TREE_FAR;
        } else {
            part = g_RideObstacleKinds[index] * 3 + RIDE_LEVEL6_PART_TREE_NEAR;
        }
    } else if (kind == RIDE_OBSTACLE_TOWER) {
        part = RIDE_LEVEL6_PART_LAMP;
    } else {
        part = kind - RIDE_OBSTACLE_LOW_A + RIDE_LEVEL6_PART_MOUND;
    }
    if (data->unk160[RIDE_OBSTACLE_VAR_PART] != part) {
        EntityPartSwap(ent, part, data->unk160[RIDE_OBSTACLE_VAR_PART]);
        data->unk160[RIDE_OBSTACLE_VAR_PART] = part;
    }
    if (part == RIDE_LEVEL6_PART_LAMP) {
        EntityPartSwap(ent, RIDE_LEVEL6_PART_TOWER, -1);
    } else {
        EntityPartSwap(ent, -1, RIDE_LEVEL6_PART_TOWER);
    }
}

static inline void RideObstacleShowLevel13(
    Entity* ent, EntityData* data, s32 index) {
    EntityPartsHideAll(ent);
    if (index == g_RideLastObstacle && g_RideCrashTimer >= 6) {
        EntityPartSwap(ent, RIDE_LEVEL13_PART_SPIRE_CRASHED, -1);
    } else if (data->pathState.z > FIXED(6200)) {
        if (g_RideObstacleKinds[index] < RIDE_OBSTACLE_LOW_A) {
            EntityPartSwap(ent, RIDE_LEVEL13_PART_SPIRE_FAR_A, -1);
            EntityPartSwap(ent, RIDE_LEVEL13_PART_SPIRE_FAR_B, -1);
        } else {
            EntityPartSwap(ent, RIDE_LEVEL13_PART_MOUND_FAR_A, -1);
            EntityPartSwap(ent, RIDE_LEVEL13_PART_MOUND_FAR_B, -1);
        }
    } else if (g_RideObstacleKinds[index] >= RIDE_OBSTACLE_LOW_A) {
        EntityPartSwap(ent, RIDE_LEVEL13_PART_MOUND, -1);
    } else {
        EntityPartSwap(ent, RIDE_LEVEL13_PART_SPIRE, -1);
    }
}

// Main script of an obstacle's actor (DTREE).
void RideObstacleActorUpdate(ScriptCtx* ctx) {
    Entity* ent;
    EntityData* data;
    Entity* spawn;
    EntityData* spawnData;
    s32 index;
    s16 kind;
    s32 fallMode;
    s16 angle;

    ent = ctx->entity;
    data = ent->data;
    index = data->unk160[RIDE_OBSTACLE_VAR_INDEX];
    if (data->unk160[RIDE_OBSTACLE_VAR_HIT] == 0) {
        if (index < 0 ||
            g_RideObstacleVisibility[index] == RIDE_OBSTACLE_HIDDEN ||
            g_RideObstacleVisibility[index] == RIDE_OBSTACLE_SHOWN) {
            index = RideObstacleNextVisible();
        }
        if (index >= 0) {
            g_RideObstacleVisibility[index] = RIDE_OBSTACLE_SHOWN;
            RideObstaclePlace(data, index);
            data->props.rot[0].angle = 0;
            angle = -g_RideHeading;
            data->props.rot[1].angle = g_RideObstacleYaws[index] + angle;
            if (g_RideConfig != &s_RideConfigLevel3) {
                data->props.rot[2].angle =
                    (g_RideObstacleKinds[index] == RIDE_OBSTACLE_LOW_A ||
                     g_RideObstacleKinds[index] == RIDE_OBSTACLE_LOW_B)
                        ? g_RideObstacleFall[index]
                        : 0;
            }
            data->flags.half[0] &= ~ENTITY_HIDDEN;
            data->props.flags |= PROPS_COLLIDABLE;
            if (g_RideConfig->hasObstacleLod == 1) {
                RideObstacleLodUpdate(ent, data, index);
            } else if (g_RideConfig == &s_RideConfigLevel3) {
                EntityPartsShowAll(ent);
                if (data->pathState.z > FIXED(6200)) {
                    EntityPartSwap(ent, -1, RIDE_LEVEL3_PART_SPECKS);
                }
                if (g_RideObstacleKinds[index] >= RIDE_OBSTACLE_LOW_A) {
                    EntityPartSwap(ent, -1, RIDE_LEVEL3_PART_ROCKET);
                    EntityPartSwap(ent, -1, RIDE_LEVEL3_PART_FLAMES);
                    if (g_RideObstacleKinds[index] == RIDE_OBSTACLE_DESTROYED) {
                        EntityPartSwap(ent, -1, RIDE_LEVEL3_PART_CRYSTAL);
                    }
                } else if ((RngNext() & 0xFFF) >= 0xFFB) {
                    g_RideObstacleKinds[index] = RIDE_OBSTACLE_DESTROYED;
                    RideObstacleExplosionSpawn(ent);
                    g_RideObstacleFall[index] =
                        g_RideObstaclePositions[index].vy;
                    //! @bug ActorCreate can return NULL (no free node or heap);
                    //! it is used unchecked here and in the call below.
                    spawn = ActorCreate(ACTOR_CLASS_DTREE, 0);
                    spawnData = spawn->data;
                    spawnData->unk160[RIDE_OBSTACLE_VAR_PART] = -1;
                    spawnData->unk160[RIDE_OBSTACLE_VAR_HIT] = 2;
                    spawnData->flags.half[0] |= ENTITY_NO_CULL;
                    spawnData->unk160[RIDE_OBSTACLE_VAR_INDEX] = index;
                    spawnData->unk160[RIDE_OBSTACLE_VAR_LAUNCH_DELAY] = 30;
                    spawnData->props.flags &= ~PROPS_ON_PATH;
                    RideObstaclePlace(spawnData, index);
                    spawnData->props.rot[1].angle =
                        g_RideObstacleYaws[index] - g_RideHeading;
                    spawnData->props.rot[2].angle = g_RideObstacleFall[index];
                    EntityPartsHideAll(spawn);
                    EntityPartSwap(spawn, RIDE_LEVEL3_PART_ROCKET, -1);
                }
            } else if (g_RideConfig == &s_RideConfigLevel13) {
                RideObstacleShowLevel13(ent, data, index);
            } else {
                EntityPartsHideAll(ent);
                kind = g_RideObstacleKinds[index];
                if (kind == RIDE_OBSTACLE_LOW_A ||
                    kind == RIDE_OBSTACLE_LOW_B) {
                    if (kind & 1) {
                        if (data->pathState.z < FIXED(6200)) {
                            EntityPartSwap(ent, RIDE_LEVEL9_PART_BRUSH, -1);
                        }
                        EntityPartSwap(ent, RIDE_LEVEL9_PART_SKULL, -1);
                    } else {
                        g_RideObstaclePositions[index].vx -= 60;
                        data->pathState.y -= FIXED(200);
                        g_RideObstacleFall[index] -= 0xC0;
                        EntityPartSwap(ent, RIDE_LEVEL9_PART_TUMBLEWEED, -1);
                    }
                } else {
                    if (kind < RIDE_OBSTACLE_LOW_A) {
                        RideObstacleShowByDepth(ent, data->pathState.z);
                    } else if (kind != RIDE_OBSTACLE_FALLEN) {
                        g_RideObstacleFall[index] = 0;
                        spawn = ActorCreate(ACTOR_CLASS_DTREE, 0);
                        spawnData = spawn->data;
                        spawnData->unk160[RIDE_OBSTACLE_VAR_INDEX] = index;
                        spawnData->unk160[RIDE_OBSTACLE_VAR_PART] = -1;
                        if (g_RideObstacleKinds[index] ==
                            RIDE_OBSTACLE_ENEMY_HIT) {
                            fallMode = 1;
                        } else {
                            fallMode = 2;
                        }
                        spawnData->flags.half[0] |= ENTITY_NO_CULL;
                        spawnData->unk160[RIDE_OBSTACLE_VAR_HIT] = fallMode;
                        spawnData->props.flags &= ~PROPS_ON_PATH;
                        RideObstaclePlace(spawnData, index);
                        spawnData->props.rot[1].angle =
                            g_RideObstacleYaws[index] - g_RideHeading;
                        spawnData->props.rot[2].angle =
                            g_RideObstacleFall[index];
                        if (g_RideObstacleKinds[index] ==
                            RIDE_OBSTACLE_PLAYER_HIT) {
                            spawnData->props.rot[0].angle = 0;
                            g_RideObstacleFallYaws[index] =
                                (g_RideHeading - g_RideObstacleYaws[index] -
                                 0x400) &
                                0xFFF;
                            spawnData->props.rot[1].angle =
                                (spawnData->props.rot[1].angle +
                                 g_RideObstacleFallYaws[index]) &
                                0xFFF;
                        }
                        EntityPartsHideAll(spawn);
                        RideObstacleShowByDepth(spawn, spawnData->pathState.z);
                        g_RideObstacleKinds[index] = RIDE_OBSTACLE_FALLEN;
                    }
                    if (data->pathState.z < FIXED(3000)) {
                        EntityPartSwap(ent, RIDE_LEVEL9_PART_STUMP, -1);
                        EntityPartSwap(ent, RIDE_LEVEL9_PART_BRUSH, -1);
                    }
                }
            }
        } else {
            data->flags.half[0] |= ENTITY_HIDDEN;
            data->props.flags &= ~PROPS_COLLIDABLE;
        }
        data->unk160[RIDE_OBSTACLE_VAR_INDEX] = index;
        return;
    }
    if (g_RideRestartTimer >= 20) {
        data->flags.half[0] |= ENTITY_REMOVE;
    }
    EntityPartsHideAll(ent);
    angle = -g_RideHeading;
    data->props.rot[1].angle = g_RideObstacleYaws[index] + angle;
    RideObstaclePlace(data, index);
    data->props.rot[1].angle = (g_RideObstacleYaws[index] + angle) & 0xFFF;
    if (g_RideConfig == &s_RideConfigLevel3) {
        EntityPartSwap(ent, RIDE_LEVEL3_PART_ROCKET, -1);
        if (data->unk160[RIDE_OBSTACLE_VAR_LAUNCH_DELAY] == 0) {
            data->pathState.y = FIXED(g_RideObstacleFall[index]);
            if ((g_RideObstacleFall[index] -= 100) < -3000) {
                data->flags.half[0] |= ENTITY_REMOVE;
            }
        } else if (--data->unk160[RIDE_OBSTACLE_VAR_LAUNCH_DELAY] == 0) {
            SfxPlayVoice(SOUND_RIDE_ROCKET_LAUNCH, 0xFFF, SFX_PAN_CENTER,
                         SFX_NOT_POSITIONAL);
        }
    } else if (g_RideConfig == &s_RideConfigLevel13) {
        data->props.rot[1].angle = 0;
        EntityPartSwap(ent, 7, -1);
    } else if (g_RideConfig == &s_RideConfigLevel9) {
        data->props.rot[2].angle = g_RideObstacleFall[index];
        if (data->unk160[RIDE_OBSTACLE_VAR_HIT] == 2) {
            data->props.rot[1].angle =
                (data->props.rot[1].angle + g_RideObstacleFallYaws[index]) &
                0xFFF;
        }
        if (g_RideObstacleVisibility[index] == RIDE_OBSTACLE_HIDDEN ||
            g_RideObstacleKinds[index] != RIDE_OBSTACLE_FALLEN) {
            data->flags.half[0] |= ENTITY_REMOVE;
        }
        RideObstacleShowByDepth(ent, data->pathState.z);
        if (g_RideObstacleFall[index] < 0x400) {
            if (data->unk160[RIDE_OBSTACLE_VAR_HIT] == 2) {
                g_RideObstacleFall[index] += 0x100;
            } else {
                g_RideObstacleFall[index] += 0x40;
            }
        } else if (g_RideObstacleFall[index] == 0x400) {
            SfxPlayVoice(
                SOUND_RIDE_CACTUS_FALL, RideDepthVolume(data->pathState.z),
                SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
            g_RideObstacleFall[index] = 0x401;
        }
    }
}

// Main script of a GRUNTA circling an obstacle.
void RideGruntUpdate(ScriptCtx* ctx) {
    Entity* ent;
    EntityData* data;
    s32 index;

    ent = ctx->entity;
    data = ent->data;
    index = data->unk160[RIDE_GRUNT_VAR_OBSTACLE];
    if (g_RideObstacleVisibility[index] == RIDE_OBSTACLE_HIDDEN ||
        g_RideRestartTimer > 0) {
        data->flags.half[0] |= ENTITY_REMOVE;
        g_RideGruntCount--;
    }
    if (data->pathState.z > FIXED(6200)) {
        EntityPartSwap(ent, -1, 2);
    } else {
        EntityPartSwap(ent, 2, -1);
    }
    data->pathState.x = FIXED(g_RideObstacleViewPositions[index].vx) +
                        SINE(g_RideObstacleYaws[index]) * 400;
    data->pathState.y = FIXED(g_RideObstacleViewPositions[index].vy);
    data->pathState.z = FIXED(g_RideObstacleViewPositions[index].vz) +
                        SINE((g_RideObstacleYaws[index] + 0x400) & 0xFFF) * 400;
    data->props.rot[1].angle = g_RideObstacleYaws[index] + 0x400;
    g_RideObstacleYaws[index] = (g_RideObstacleYaws[index] - 0x20) & 0xFFF;
}

static inline void RideEnemyVolumeUpdate(EntityData* data) {
    s32 volume;
    s32 diff;

    if (g_RideFrameCount >= 31) {
        volume = RideDepthVolume(data->pathState.z);
        diff = g_RideEnemyVolume - volume;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff < 16) {
            g_RideEnemyVolume = volume;
        } else {
            g_RideEnemyVolume += (volume - g_RideEnemyVolume) >> 4;
        }
    }
}

static inline s32 RideEnemyPan(EntityData* data) {
    if ((data->pathState.x < 0 ? -data->pathState.x : data->pathState.x) <
        FIXED(2048)) {
        return (data->pathState.x >> 17) + 0x40;
    }
    if (data->pathState.x < 0) {
        return 0;
    }
    return 0x7F;
}

static inline s32 RideEnemyStepSound(void) {
    switch (RngNext() & 3) {
    case 0:
        return SOUND_RIDE_LEVEL9_ENEMY_STEP_1;

    case 1:
        return SOUND_RIDE_LEVEL9_ENEMY_STEP_2;

    case 2:
        return SOUND_RIDE_LEVEL9_ENEMY_STEP_3;

    default:
        return SOUND_RIDE_LEVEL9_ENEMY_STEP_4;
    }
}

static inline void RideEnemyStepParticleSpawn(EntityPoint* point) {
    Particle* node = ParticleCreate(0);

    if (node != NULL) {
        SpriteInit(node->sprite, SHEET_SMOKE_PUFF);
        node->color.c.r = 64;
        node->color.c.g = 64;
        node->color.c.b = 64;
        node->rotX = 0x400;
        node->velZ = -g_RideSpeed * 1024;
        node->sprite->scale = 179;
        node->x = point->pos[0];
        node->y = point->pos[1] - FIXED(10);
        node->z = point->pos[2];
    }
}

// The fewer hits left, the lighter the smoke.
static inline s32 RideEnemySmokeShade(void) {
    s32 half = g_RideConfig->enemyHits >> 1;
    s32 quarter = g_RideConfig->enemyHits >> 2;

    if (g_RideEnemyHits <= half - quarter) {
        return 112;
    } else if (g_RideEnemyHits <= half) {
        return 95;
    } else if (g_RideEnemyHits <= half + quarter) {
        return 72;
    } else {
        return 48;
    }
}

// Away from an obstacle; else short swerves to a random side, 200 frames apart.
static inline void RideEnemySteerUpdate(void) {
    if (g_RideEnemyAvoiding != 0) {
        if (g_RideEnemySwerveSide == 0) {
            if (g_RideEnemySteer < 0x400) {
                g_RideEnemySteer += 0x12C;
            }
        } else if (g_RideEnemySteer >= -0x3FF) {
            g_RideEnemySteer -= 0x12C;
        }
    } else {
        g_RideEnemySwerveTimer++;
        if (g_RideEnemySwerveTimer >= 0) {
            if (g_RideEnemySwerveTimer == 0) {
                g_RideEnemySwerveSide = RngNext() & 1;
            } else if (g_RideEnemySwerveTimer > 32) {
                g_RideEnemySwerveTimer = -200;
            }
            if (g_RideEnemySwerveSide == 0) {
                if (g_RideEnemySteer < 0x100) {
                    g_RideEnemySteer += 0x20;
                }
            } else if (g_RideEnemySteer >= -0xFF) {
                g_RideEnemySteer -= 0x20;
            }
        } else if (g_RideEnemySteer > 0x200) {
            g_RideEnemySteer -= 0x200;
        } else if (g_RideEnemySteer < -0x200) {
            g_RideEnemySteer += 0x200;
        } else {
            g_RideEnemySteer = 0;
        }
    }
}

// Too far from the player, or out of range too long, the enemy comes back
// hidden ahead of him.
static inline void RideEnemyPlaceAhead(EntityData* data) {
    s32 angle;

    g_RideEnemyHeading = g_RideHeading;
    data->flags.half[0] |= ENTITY_HIDDEN;
    data->props.flags &= ~PROPS_COLLIDABLE;
    g_RideEnemyOutOfRangeTimer = 0;
    g_RideEnemyInRangeTimer = 0;
    g_RideEnemySteer = 0;
    angle = g_RideEnemyHeading;
    g_RideEnemyPosition[0] = g_RidePosition[0] + ((SINE(angle) * 8687) >> 11);
    g_RideEnemyPosition[2] =
        g_RidePosition[2] + ((SINE((angle + 0x400) & 0xFFF) * 17384) >> 12);
}

// After a missile that missed.
static inline void RideEnemyTaunt(EntityData* data) {
    g_RideMissileMissed = 0;
    if (!g_RideConfig->isBeast) {
        s32 sound;

        if (g_RideConfig == &s_RideConfigLevel3) {
            if (RngNext() & 1) {
                sound = SOUND_RIDE_LEVEL3_ENEMY_NANA;
            } else {
                sound = SOUND_RIDE_LEVEL3_ENEMY_LAUGH;
            }
        } else if (g_RideConfig == &s_RideConfigLevel6) {
            switch (RngNext() & 3) {
            case 0:
                sound = SOUND_RIDE_LEVEL6_ENEMY_YEEHAW;
                break;

            case 2:
                sound = SOUND_RIDE_LEVEL6_ENEMY_CATCH;
                break;

            case 1:
            default:
                sound = SOUND_RIDE_LEVEL6_ENEMY_COME_ON;
                break;
            }
        } else {
            sound = 0x4D;
        }
        SfxPlayVoice(
            sound, SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
    }
    if (RngNext() & 1) {
        ENTITY_SET_CLIP(data, RIDE_ENEMY_CLIP_TAUNT_A);
    } else {
        ENTITY_SET_CLIP(data, RIDE_ENEMY_CLIP_TAUNT_B);
    }
}

static inline void RideEnemyYawUpdate(void) {
    if (ABS(g_RideEnemySteer) > 0x40 &&
        (g_RideMaxSpeed >> 1) < g_RideEnemySpeed) {
        g_RideEnemyYaw += (g_RideEnemySteer - g_RideEnemyYaw) >> 4;
    } else {
        g_RideEnemyYaw -= g_RideEnemyYaw >> 3;
    }
}

static inline void RideEnemyLand(void) {
    s32 sound;

    if (RngNext() & 1) {
        sound = SOUND_RIDE_WEX_YEAH;
    } else {
        sound = SOUND_RIDE_WEX_LATER;
    }
    SfxPlayVoice(sound, SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
    if (g_RideConfig == &s_RideConfigLevel6) {
        SfxPlayVoice(SOUND_RIDE_SPLASH, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                     SFX_NOT_POSITIONAL);
    }
    g_RideEnemyHits = -5000;
    g_RideEnemyBurnTimer = 0;
}

static inline void RideEnemyThrow(Entity* ent, EntityData* data) {
    s32 sound;

    g_RideEnemyHeading = 0x100;
    ENTITY_SET_CLIP(data, RIDE_ENEMY_CLIP_THROWN);
    g_RideEnemyHits = -3000;
    if (g_RideConfig != &s_RideConfigLevel9) {
        EntityPartSwap(ent, -1, RIDE_ENEMY_PART_VEHICLE);
    }
    if (g_RideConfig == &s_RideConfigLevel13) {
        EntityPartSwap(ent, -1, 1);
    }
    if (g_RideConfig == &s_RideConfigLevel3) {
        sound = SOUND_RIDE_LEVEL3_ENEMY_DIE;
    } else if (g_RideConfig == &s_RideConfigLevel6) {
        sound = SOUND_RIDE_LEVEL6_ENEMY_DIE;
    } else {
        sound = 0x4B;
    }
    SfxPlayVoice(sound, SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
}

static inline void RideEnemyThrownUpdate(void) {
    s16 sine = SINE(g_RideEnemyHeading);

    g_RideEnemyPosition[0] += (g_RideHeadingSin * g_RideSpeed) >> 11;
    g_RideEnemyPosition[2] += (g_RideHeadingCos * g_RideSpeed) >> 11;
    g_RideEnemyHeading = (g_RideEnemyHeading + 0x40) & 0xFFF;
    g_RideEnemyPosition[1] = g_RidePosition[1] + (-(sine * 1000) >> 12);
    if (g_RideEnemyHeading > 0x800) {
        g_RideEnemyHeading = 0;
        g_RideEnemyHits = -4000;
        g_RideSpeed = 0;
    }
}

static inline void RideEnemyEndUpdate(EntityData* data) {
    g_RideEnemyHits--;
    if (g_RideConfig == &s_RideConfigLevel3) {
        g_RideEnemyHeading += 0xD;
        data->props.rot[0].angle += 0x1D;
        g_RideEnemyPosition[0] += (g_RideHeadingSin << 5) >> 11;
        g_RideEnemyPosition[2] += (g_RideHeadingCos << 5) >> 11;
    } else if (
        g_RideConfig == &s_RideConfigLevel6 && g_RideEnemyHits == -5045) {
        SfxPlayVoice(SOUND_RIDE_LEVEL6_ENEMY_DANG_1, SFX_VOLUME_FULL,
                     SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
    } else if (g_RideConfig->isBeast == 1 && g_RideEnemyHits == -5070) {
        ENTITY_SET_CLIP(data, 16);
    }
}

static inline void RideEnemyClipUpdate(EntityData* data, s32 action) {
    if (data->animFlags & ANIM_ENDED) {
        if (g_RideConfig->isBeast == 1) {
            if ((g_ScriptGlobals.vars.difficulty == DIFFICULTY_EASY &&
                 g_RideEnemyAttackCounter != 3) ||
                (data->pathState.z >> 12) - g_RideViewOrigin[2] > 2000 ||
                data->props.clipRequest == RIDE_ENEMY_CLIP_ATTACK ||
                g_RideEnemyHits <= 0) {
                g_RideEnemyAttackCounter++;
                if (g_RideEnemyAttackCounter >= 4) {
                    g_RideEnemyAttackCounter = 0;
                }
                ENTITY_SET_CLIP(
                    data,
                    g_RideConfig
                        ->enemyClips[data->props.clipRequest * 8 + action]);
            } else {
                g_RideEnemyAttackCounter = 0;
                ENTITY_SET_CLIP(data, RIDE_ENEMY_CLIP_ATTACK);
                SfxPlayVoice(SOUND_RIDE_LEVEL9_ENEMY_ATTACK, g_RideEnemyVolume,
                             SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
            }
        } else {
            ENTITY_SET_CLIP(
                data,
                g_RideConfig->enemyClips[data->props.clipRequest * 8 + action]);
        }
    }
}

static inline void RideEnemyJumpUpdate(void) {
    if (g_RideEnemyJumpAmplitude < 40) {
        g_RideEnemyJumpHeight = 0;
        g_RideEnemyJumpAmplitude = 0;
    } else {
        g_RideEnemyJumpHeight =
            g_RideEnemyJumpAmplitude * SINE(g_RideEnemyJumpPhase);
        g_RideEnemyJumpPhase += 0x80 + ((g_RideEnemySpeed - g_RideSpeed) >> 1);
        if (g_RideEnemyJumpPhase >= 0x800) {
            g_RideEnemyJumpPhase -= 0x800;
            g_RideEnemyJumpAmplitude >>= 1;
        }
    }
}

// Main script of the enemy (DBADDIE) and of its reflection. Past
// its last hit g_RideEnemyHits is the stage of its end: -3000 while it is
// thrown up, -4000 as it lands, then down from -5000 until RidePlayerUpdate
// ends the level.
void RideEnemyUpdate(ScriptCtx* ctx) {
    s16 rel[4];
    s32 view[4];
    s32 pos[4];
    s32 vel[4];
    Entity* ent;
    EntityData* data;
    s32 angle;
    s32 action;
    s32 speed;
    s32 i;
    Particle* node;
    EntityPoint* point;
    s32 depth;
    s32 sideDist;
    s32 shade;

    ent = ctx->entity;
    action = 0;
    data = ent->data;
    angle = g_RideEnemyHeading & 0xFFF;
    if (data->unk160[RIDE_ENEMY_VAR_IS_MIRROR] == 0) {
        if (g_RideEnemyBurnTimer > 0) {
            g_RideEnemyBurnTimer--;
            RideBurnSpawn(ent, g_RideEnemyBurnTimer);
        }
        if (g_RideEnemyHits > 0) {
            HudGaugeUpdate(
                &g_RideEnemyGauge,
                (g_RideEnemyHits * HUD_GAUGE_MAX) / g_RideConfig->enemyHits);
            if (g_RideConfig == &s_RideConfigLevel9) {
                point = data->points;
                for (i = 0; i < data->boxCounts[BOX_POINTS]; i++, point++) {
                    if (point->id == POINT_RIDE_ENEMY_STEP_A ||
                        point->id == POINT_RIDE_ENEMY_STEP_B) {
                        SfxPlayVoice(RideEnemyStepSound(), g_RideEnemyVolume,
                                     SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
                        RideEnemyStepParticleSpawn(point);
                    }
                }
            }
            if (g_RideEnemyHits <= g_RideConfig->enemyHits - 2) {
                if (g_RideEnemyDamageFxTimer == 0) {
                    if (g_RideEnemySteer == 0) {
                        pos[0] = 0;
                        pos[1] = 0;
                        pos[2] = 0;
                        if (g_RideConfig->isBeast == 1) {
                            pos[1] = -150;
                        }
                        RideSparksSpawn(ent, pos, 2, 0);
                    }
                    g_RideEnemyDamageFxTimer = RngRange(16, 64);
                }
                g_RideEnemyDamageFxTimer--;
            }
            if (!g_RideConfig->isBeast &&
                g_RideEnemyHits <= g_RideConfig->enemyHits - 1 &&
                !(g_RideFrameCount & 1)) {
                pos[0] = ent->matrix.t[0];
                pos[1] = ent->matrix.t[1];
                pos[2] = ent->matrix.t[2];
                vel[0] = FIXED(RngRange(-16, 16));
                vel[1] = FIXED(RngRange(-16, 16));
                vel[2] = -FIXED(16);
                node = ParticleSpawn(7, pos, vel, 0);
                if (node != NULL) {
                    shade = RideEnemySmokeShade();
                    node->color.c.step[0] = -3;
                    node->color.c.step[1] = -3;
                    node->color.c.step[2] = -3;
                    node->color.c.r = shade;
                    node->color.c.g = shade;
                    node->color.c.b = shade;
                    node->scaleStep = -5;
                    node->sprite->scale = RngRange(100, 150);
                }
            }
            if (g_RideEnemyHits <= g_RideConfig->enemyHits - 3 &&
                !(g_RideFrameCount & 7)) {
                pos[0] = ent->matrix.t[0];
                pos[1] = ent->matrix.t[1] + FIXED(200);
                if (g_RideConfig->isBeast == 1) {
                    pos[1] -= FIXED(150);
                }
                pos[2] = ent->matrix.t[2];
                //! @bug Without the FIXED of the other velocities the
                //! particle hardly moves.
                vel[0] = RngRange(-4, 4);
                vel[1] = RngRange(-4, 4);
                vel[2] = 0;
                node = ParticleSpawn(SHEET_EXPLOSION, pos, vel, 0);
                if (node != NULL) {
                    shade = RngRange(64, 128);
                    node->color.c.r = shade;
                    node->color.c.g = shade;
                    node->color.c.b = shade;
                    node->color.c.step[0] = -3;
                    node->color.c.step[1] = -3;
                    node->color.c.step[2] = -3;
                    node->sprite->scale = RngRange(100, 150);
                }
            }
            g_RideEnemyHeading =
                (g_RideEnemyHeading - (g_RideEnemySteer >> 5)) & 0xFFF;
            RideEnemySteerUpdate();
            rel[0] = (data->pathState.x >> 12) - g_RideViewOrigin[0];
            rel[2] = (data->pathState.z >> 12) - g_RideViewOrigin[2];
            depth = rel[2];
            if (depth >= 18385 || (sideDist = ABS(rel[0])) >= 10001 ||
                g_RideEnemyOutOfRangeTimer > 128) {
                RideEnemyPlaceAhead(data);
                angle = g_RideEnemyHeading;
                speed = g_RideSpeed - 2;
                if (!g_RideConfig->isBeast) {
                    speed = g_RideSpeed - 12;
                }
                if (g_RideLeftDamage >= 3 || g_RideRightDamage >= 3) {
                    speed += 3;
                }
            } else if (sideDist > depth + g_RideConfig->enemyViewMargin) {
                g_RideEnemyOutOfRangeTimer++;
                g_RideEnemyHeading = g_RideHeading;
                data->flags.half[0] |= ENTITY_HIDDEN;
                data->props.flags &= ~PROPS_COLLIDABLE;
                g_RideEnemyInRangeTimer = 0;
                g_RideEnemySteer = 0;
                angle = g_RideEnemyHeading;
                speed = g_RideMaxSpeed + 40;
                if (!g_RideConfig->isBeast) {
                    speed = g_RideMaxSpeed + 120;
                }
                rel[2] = 4096;
            } else if (depth < g_RideConfig->enemyNearDist) {
                speed = g_RideMaxSpeed;
                if (sideDist >= 1501) {
                    g_RideEnemyInRangeTimer = 0;
                    g_RideEnemyOutOfRangeTimer++;
                } else {
                    g_RideEnemyOutOfRangeTimer = 0;
                    g_RideEnemyInRangeTimer++;
                    data->flags.half[0] &= ~ENTITY_HIDDEN;
                    data->props.flags |= PROPS_COLLIDABLE;
                    if (data->props.clipRequest == RIDE_ENEMY_CLIP_IDLE &&
                        g_RideMissileMissed != 0 &&
                        g_RideEnemyJumpAmplitude == 0) {
                        RideEnemyTaunt(data);
                    }
                }
            } else {
                if (depth > 16384) {
                    data->flags.half[0] |= ENTITY_HIDDEN;
                    data->props.flags &= ~PROPS_COLLIDABLE;
                } else {
                    data->flags.half[0] &= ~ENTITY_HIDDEN;
                    data->props.flags |= PROPS_COLLIDABLE;
                }
                g_RideEnemyOutOfRangeTimer = 0;
                g_RideEnemyInRangeTimer++;
                if (g_RideConfig == &s_RideConfigLevel13) {
                    speed = g_RideMaxSpeed - 80;
                } else if (!g_RideConfig->isBeast) {
                    speed = g_RideMaxSpeed - 40;
                } else {
                    speed = g_RideMaxSpeed - 20;
                }
            }
            RideMaxSpeedReset();
            if (!g_RideConfig->isBeast && rel[2] < 4096) {
                g_RideMaxSpeed += (4096 - rel[2]) >> 5;
            }
            if (rel[0] < 0) {
                rel[0] = -rel[0];
            }
            data->props.axisScale[0] = g_RideEnemyScale;
            if (rel[0] > 500 && rel[2] < 4096) {
                data->props.axisScale[0] =
                    g_RideEnemyScale +
                    ((((rel[0] - 500) >> 7) * (4096 - rel[0])) >> 12);
            }
            data->props.axisScale[1] = data->props.axisScale[0];
            data->props.axisScale[2] = data->props.axisScale[0];
            if (g_RideEnemyBoostTimer == 0) {
                g_RideEnemySpeed = speed;
            } else {
                if (g_RideEnemyBoostTimer == 80) {
                    ENTITY_SET_CLIP(data, RIDE_ENEMY_CLIP_HURT);
                    pos[0] = ent->matrix.t[0];
                    pos[1] = ent->matrix.t[1];
                    pos[2] = ent->matrix.t[2];
                    for (i = 0; i < 12; i++) {
                        vel[0] = FIXED(RngRange(-50, 50));
                        vel[1] = FIXED(RngRange(-64, 0));
                        vel[2] = FIXED(RngRange(-50, 50));
                        node = ParticleSpawn(SHEET_BURST, pos, vel, 0);
                        if (node != NULL) {
                            node->color.c.g = 100;
                            node->color.c.r = 0;
                            node->color.c.b = 0;
                            node->accelY = 0x4000;
                            node->sprite->scale = RngRange(2, 76);
                        }
                    }
                }
                g_RideEnemySpeed = speed + (speed >> 1);
                g_RideEnemyBoostTimer--;
            }
            if (g_RideRestartTimer == 0) {
                g_RideEnemyPosition[0] +=
                    (SINE(angle) * g_RideEnemySpeed) >> 12;
                g_RideEnemyPosition[2] +=
                    (SINE((angle + 0x400) & 0xFFF) * g_RideEnemySpeed) >> 12;
            }
            RideEnemyYawUpdate();
            if (g_RideConfig->exhaustCount != 0) {
                RideEnemyVolumeUpdate(data);
                if (g_RideEnemyVoice == 0) {
                    g_RideEnemyVoice = SfxPlayVoice(
                        SOUND_RIDE_ENEMY_JET_LOOP, g_RideEnemyVolume,
                        SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
                } else {
                    // The pan goes into `i`, which crosses the calls in $s1.
                    i = RideEnemyPan(data);
                    SfxVoiceUpdate(g_RideEnemyVoice, SOUND_RIDE_ENEMY_JET_LOOP,
                                   g_RideEnemyVolume, i, SFX_PITCH_NORMAL);
                }
            }
            if (g_RideConfig->isBeast == 1) {
                RideEnemyVolumeUpdate(data);
                if (g_RideEnemyVoice == 0) {
                    g_RideEnemyVoice =
                        SfxPlayVoice(SOUND_RIDE_SAW_LOOP, g_RideEnemyVolume,
                                     SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
                } else {
                    // The pan goes into `i`, which crosses the calls in $s1.
                    i = RideEnemyPan(data);
                    SfxVoiceUpdate(g_RideEnemyVoice, SOUND_RIDE_SAW_LOOP,
                                   g_RideEnemyVolume, i, SFX_PITCH_NORMAL);
                }
            }
        } else {
            HudGaugeUpdate(&g_RideEnemyGauge, 0);
            if (g_RideEnemyHits >= -4999) {
                g_RideEnemyBurnTimer = 100;
                g_RideEnemyPosition[0] +=
                    (g_RideHeadingSin * g_RideSpeed) >> 11;
                g_RideEnemyPosition[2] +=
                    (g_RideHeadingCos * g_RideSpeed) >> 11;
                if (g_RideEnemyHits != -3000) {
                    g_RideEnemyHeading = 0;
                    g_RideShakeTimer = 10;
                    pos[0] = 0;
                    pos[1] = 0;
                    pos[2] = 0;
                    RideSparksSpawn(ent, pos, 0, 30);
                    RideSparksSpawn(ent, pos, 1, 30);
                    pos[0] = -20;
                    RideSparksSpawn(ent, pos, 0, 30);
                    RideSparksSpawn(ent, pos, 1, 30);
                    pos[0] = 20;
                    RideSparksSpawn(ent, pos, 0, 30);
                    RideSparksSpawn(ent, pos, 1, 30);
                    if (g_RideConfig != &s_RideConfigLevel3 ||
                        g_RideEnemyHits >= -3999) {
                        SfxPlayVoice(SOUND_RIDE_EXPLOSION_B, SFX_VOLUME_FULL,
                                     SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
                        RideExplosionSpawn(ent, pos);
                        RideExplosionSpawn(ent, pos);
                    }
                    if (g_RideEnemyHits == -4000) {
                        RideEnemyLand();
                    } else {
                        RideEnemyThrow(ent, data);
                    }
                } else {
                    RideEnemyThrownUpdate();
                }
            } else {
                RideEnemyEndUpdate(data);
                if (!(g_RideFrameCount & 7)) {
                    pos[0] = 0;
                    pos[1] = 0;
                    pos[2] = 0;
                    RideSparksSpawn(ent, pos, 0, 30);
                }
            }
            RideFinishPositionSet();
        }
        if (g_RideEnemyJumpAmplitude >= 151) {
            action = 3;
        } else if (g_RideEnemySteer > 0) {
            action = 1;
        } else if (g_RideEnemySteer < 0) {
            action = 2;
        }
        RideEnemyClipUpdate(data, action);
        RideEnemyJumpUpdate();
        if (g_RideEnemyHits > 0 && g_RideConfig->exhaustCount != 0) {
            for (i = 0; i < g_RideConfig->exhaustCount; i++) {
                RideEnemyExhaustSpawn(ent, g_RideConfig->exhaustOffsets[i]);
            }
        }
    }
    rel[0] = g_RideEnemyPosition[0] - g_RidePosition[0];
    rel[1] = g_RideEnemyPosition[1];
    rel[2] = g_RideEnemyPosition[2] - g_RidePosition[2];
    if (data->unk160[RIDE_ENEMY_VAR_IS_MIRROR] == 1) {
        rel[1] = g_RideEnemyPosition[1] + 300;
        if (g_RideEnemyHits <= 0) {
            EntityPartsHideAll(ent);
        }
        data->props.rot[2].angle = 0;
    } else {
        data->props.rot[2].angle = g_RideEnemySteer >> 2;
    }
    gte_ldv0(rel);
    gte_rtv0tr();
    gte_stlvl(view);
    data->props.rot[1].angle =
        angle - g_RideHeading - (s16)(g_RideEnemyYaw - 0x800);
    data->pathState.x = FIXED(view[0]);
    data->pathState.z = FIXED(view[2]);
    if (data->unk160[RIDE_ENEMY_VAR_IS_MIRROR] == 1) {
        data->pathState.y = FIXED(view[1]) + g_RideEnemyJumpHeight;
    } else {
        data->pathState.y = FIXED(view[1]) - g_RideEnemyJumpHeight;
        g_RideEnemyPrevViewPosition[0] = data->pathState.x;
        g_RideEnemyPrevViewPosition[1] = data->pathState.y;
        g_RideEnemyPrevViewPosition[2] = data->pathState.z;
    }
    g_RideEnemyAvoiding = 0;
}

// The enemy's attack box touches an obstacle that is not a low one: a bike
// swerves, and is knocked aside within 100 units; a beast fells it.
void RideEnemyContact(ScriptCtx* ctx) {
    s32 delta[3];
    Entity* ent;
    EntityData* data;
    EntityData* other;
    s32 index;
    s32 kind;
    s32 dx;
    s32 dz;
    s32 sound;

    ent = ctx->entity;
    data = ent->data;
    other = data->contact->data;
    index = data->unk160[RIDE_ENEMY_VAR_IS_MIRROR];
    if (data->contactBox->type != BOX_ATTACK ||
        other->contactBox->type != BOX_HURT) {
        return;
    }
    kind = g_RideObstacleKinds[other->unk160[RIDE_OBSTACLE_VAR_INDEX]];
    if (kind == RIDE_OBSTACLE_LOW_A) {
        return;
    }
    if (kind == RIDE_OBSTACLE_LOW_B) {
        return;
    }
    dx = other->pathState.x - data->pathState.x;
    delta[0] = ABS(dx);
    dz = other->pathState.z - data->pathState.z;
    delta[2] = ABS(dz);
    if (g_RideConfig == &s_RideConfigLevel3 && g_RideEnemyHits <= 0) {
        if (delta[2] < FIXED(100)) {
            g_RideEnemyBurnTimer = 100;
        }
        return;
    }
    if (!g_RideConfig->isBeast) {
        if (delta[2] < FIXED(100) && delta[0] < FIXED(100)) {
            if (other->pathState.x > data->pathState.x) {
                g_RideEnemySteer += 0x200;
            } else {
                g_RideEnemySteer -= 0x200;
            }
            g_RideEnemyJumpAmplitude = 250;
            delta[0] = 0;
            delta[1] = 0;
            delta[2] = 0;
            RideExplosionSpawn(ent, delta);
            if (g_RideConfig == &s_RideConfigLevel3) {
                sound = (RngNext() & 1) ? SOUND_RIDE_LEVEL3_ENEMY_HURT_1
                                        : SOUND_RIDE_LEVEL3_ENEMY_HURT_2;
            } else if (g_RideConfig == &s_RideConfigLevel6) {
                switch (RngNext() & 3) {
                default:
                case 0:
                    sound = SOUND_RIDE_LEVEL6_ENEMY_HURT_1;
                    break;
                case 1:
                    sound = SOUND_RIDE_LEVEL6_ENEMY_HURT_2;
                    break;
                case 2:
                    sound = SOUND_RIDE_LEVEL6_ENEMY_DANG_2;
                    break;
                }
            } else {
                sound = (RngNext() & 1) ? 0x4B : 0x4C;
            }
            SfxPlayVoice(
                sound, SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
        }
        g_RideEnemyAvoiding = 1;
        g_RideEnemySwerveTimer = -200;
        g_RideEnemySwerveSide = data->pathState.x > other->pathState.x;
        return;
    }
    if (delta[0] < FIXED(400) &&
        g_RideObstacleKinds[other->unk160[RIDE_OBSTACLE_VAR_INDEX]] <
            RIDE_OBSTACLE_LOW_A) {
        if (g_RideEnemyHits > 0) {
            g_RideObstacleKinds[other->unk160[RIDE_OBSTACLE_VAR_INDEX]] =
                RIDE_OBSTACLE_ENEMY_HIT;
            SfxPlayVoice(SOUND_RIDE_SAW_CUT, g_RideEnemyVolume, SFX_PAN_CENTER,
                         SFX_NOT_POSITIONAL);
        } else {
            //! @bug `index` is the enemy's own IS_MIRROR, 0, not the
            //! obstacle's: obstacle 0 falls instead of the one hit, with a
            //! new actor for each frame of the contact.
            g_RideObstacleKinds[index] = RIDE_OBSTACLE_PLAYER_HIT;
        }
    }
}

// Main script of a missile (MISSILE1, WEAPON1): lowered from
// 160 to 96 above the player, held until fire is released or he jumps, then
// flying, after the enemy if it is homing.
void RideMissileUpdate(ScriptCtx* ctx) {
    s16 rel[4];
    s32 view[4];
    s32 pos[3];
    EntityData* data;
    RideMissile* missile;
    Particle* node;
    s32 sound;
    s32 diff;
    s32 angle;
    s32 i;

    data = ctx->entity->data;
    missile = &g_RideMissiles[data->unk160[RIDE_MISSILE_VAR_SLOT]];
    if (g_RideRestartTimer >= 20) {
        data->flags.half[0] |= ENTITY_REMOVE;
    }
    switch (missile->state) {
    case RIDE_MISSILE_LOWERING:
        if (missile->y < g_RidePosition[1] - 96) {
            missile->y += 8;
        } else {
            missile->state = RIDE_MISSILE_HELD;
        }
        // fall through
    case RIDE_MISSILE_HELD:
        missile->x = g_RidePosition[0];
        missile->z = g_RidePosition[2];
        missile->heading = g_RideHeading - g_RideYaw;
        if (g_RideJumpAmplitude != 0 ||
            !(g_Pads[0].defaultButtons & (BUTTON_SQUARE | BUTTON_R3))) {
            g_RideJumpAmplitude = 30;
            g_RideJumpPhase = 0x200;
            missile->state = RIDE_MISSILE_FLYING;
            missile->speed = g_RideSpeed;
            if (missile->homing == 1) {
                RIDE_SMALL_MOTOR(250, 1);
                RIDE_BIG_MOTOR(250, 1);
                sound = SOUND_RIDE_HOMING_FIRE;
            } else {
                RIDE_SMALL_MOTOR(200, 1);
                RIDE_BIG_MOTOR(200, 1);
                sound = SOUND_RIDE_MISSILE_FIRE;
            }
            SfxPlayVoice(
                sound, SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
        }
        // fall through
    case RIDE_MISSILE_FLYING:
        // An int temporary keeps the s16 store from narrowing the
        // missile->heading load to lhu.
        angle = (missile->heading + 0x800) & 0xFFF;
        data->props.rot[1].angle = angle - g_RideHeading;
        if (missile->state == RIDE_MISSILE_FLYING) {
            if (missile->homing == 1) {
                missile->heading = g_RideEnemyHeading & 0xFFF;
                diff = g_RideEnemyPosition[0] - missile->x;
                if (ABS(diff) < 8) {
                    missile->x = g_RideEnemyPosition[0];
                } else {
                    missile->x += diff >> 3;
                }
                diff = g_RideEnemyPosition[1] - missile->y;
                if (ABS(diff) < 8) {
                    missile->y = g_RideEnemyPosition[1];
                } else {
                    missile->y += diff >> 3;
                }
                diff = g_RideEnemyPosition[2] - missile->z;
                if (ABS(diff) < 8) {
                    missile->z = g_RideEnemyPosition[2];
                } else {
                    missile->z += diff >> 3;
                }
                missile->x += (SINE(missile->heading) * g_RideEnemySpeed) >> 12;
                missile->z += (SINE((missile->heading + 0x400) & 0xFFF) *
                               g_RideEnemySpeed) >>
                              12;
            } else {
                if (g_RideConfig == &s_RideConfigLevel13) {
                    missile->speed += (g_RideSpeed + 260 - missile->speed) >> 2;
                } else {
                    missile->speed += (g_RideSpeed + 160 - missile->speed) >> 2;
                }
                missile->heading = (g_RideHeading - g_RideYaw -
                                    ((g_RideSteer + g_RideKnockSteer) >> 6)) &
                                   0xFFF;
                missile->x += (missile->speed * SINE(missile->heading)) >> 12;
                missile->z += (missile->speed *
                               SINE((missile->heading + 0x400) & 0xFFF)) >>
                              12;
            }
            pos[0] = 0;
            pos[1] = 0;
            pos[2] = 0;
            if (missile->trail[missile->trailIndex] == NULL) {
                node = ParticleSpawn(7, pos, pos, PARTICLE_NO_LIFE);
                if (node != NULL) {
                    node->color.c.r = 64;
                    node->color.c.g = 64;
                    node->color.c.b = 64;
                    node->sprite->scale = 51;
                }
                missile->trailOffsets[missile->trailIndex][0] =
                    missile->x - g_RidePosition[0];
                missile->trailOffsets[missile->trailIndex][1] =
                    missile->y - g_RidePosition[1];
                missile->trailOffsets[missile->trailIndex][2] =
                    missile->z - g_RidePosition[2];
                missile->trail[missile->trailIndex] = node;
            }
            missile->trailIndex++;
            if (missile->trailIndex == 20) {
                missile->trailIndex = 0;
            }
        }
        rel[0] = missile->x - g_RidePosition[0];
        rel[1] = missile->y - g_RidePosition[1];
        rel[2] = missile->z - g_RidePosition[2];
        gte_ldv0(rel);
        gte_rtv0tr();
        gte_stlvl(view);
        data->pathState.x = FIXED(view[0]);
        data->pathState.y = FIXED(view[1]);
        data->pathState.z = FIXED(view[2]);
        if (view[2] < -6000 || view[2] > 8192) {
            g_RideMissileMissed = 1;
            data->flags.half[0] |= ENTITY_REMOVE;
            missile->state = RIDE_MISSILE_FREE;
        }
        break;
    }
    for (i = 0; i < 20; i++) {
        node = missile->trail[i];
        if (node != NULL) {
            missile->trailOffsets[i][0] -=
                (missile->speed * SINE(missile->heading)) >> 14;
            missile->trailOffsets[i][2] -=
                (missile->speed * SINE((missile->heading + 0x400) & 0xFFF)) >>
                14;
            gte_ldv0(missile->trailOffsets[i]);
            gte_rtv0tr();
            gte_stlvl(view);
            node->x = FIXED(view[0] - 10);
            node->y = FIXED(view[1]);
            node->z = FIXED(view[2]);
        }
    }
}

void RideMissileContact(ScriptCtx* ctx) {
    s32 offset[3];
    Entity* ent;
    EntityData* data;
    RideMissile* missile;
    EntityData* other;
    s32 sound;

    ent = ctx->entity;
    data = ent->data;
    missile = &g_RideMissiles[data->unk160[RIDE_MISSILE_VAR_SLOT]];
    other = data->contact->data;
    if (data->contactBox->type != BOX_ATTACK ||
        other->contactBox->type != BOX_HURT) {
        return;
    }
    if (other->classId == ACTOR_CLASS_DBADDIE) {
        if (g_RideEnemyHits > 0) {
            g_RideEnemyHits--;
            g_RideEnemyBoostTimer = 70;
            if (g_RideConfig == &s_RideConfigLevel3) {
                sound = (RngNext() & 1) ? SOUND_RIDE_LEVEL3_ENEMY_HURT_1
                                        : SOUND_RIDE_LEVEL3_ENEMY_HURT_2;
            } else if (g_RideConfig == &s_RideConfigLevel6) {
                sound = (RngNext() & 1) ? SOUND_RIDE_LEVEL6_ENEMY_HURT_1
                                        : SOUND_RIDE_LEVEL6_ENEMY_HURT_2;
            } else {
                sound = (RngNext() & 1) ? 0x4B : 0x4C;
            }
            SfxPlayVoice(
                sound, SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
        }
        g_RideEnemyJumpAmplitude = 10;
    } else {
        if (missile->homing == 1) {
            return;
        }
        if (g_RideObstacleKinds[other->unk160[RIDE_OBSTACLE_VAR_INDEX]] ==
                RIDE_OBSTACLE_LOW_A ||
            g_RideObstacleKinds[other->unk160[RIDE_OBSTACLE_VAR_INDEX]] ==
                RIDE_OBSTACLE_LOW_B) {
            return;
        }
        g_RideMissileMissed = 1;
    }
    offset[0] = 0;
    offset[1] = FIXED(160);
    offset[2] = -FIXED(800);
    RideExplosionSpawn(ent, offset);
    g_RideShakeTimer = 10;
    data->flags.half[0] |= ENTITY_REMOVE;
    missile->state = RIDE_MISSILE_FREE;
}

void FreefallSparksSpawn(Entity* ent, FreefallBody* body) {
    s32 vel[3];
    s32 pos[3];
    Particle* node;
    s32 i;

    pos[0] = ent->matrix.t[0];
    pos[2] = ent->matrix.t[2];
    vel[2] = 0;
    for (i = 0; i < 15; i++) {
        vel[0] = (RngRange(-100, 100) - body->x) << 7;
        vel[1] = (RngRange(-100, 0) - body->y) << 7;
        pos[0] = ent->matrix.t[0] + FIXED((RngNext() & 0xFF) - 0x80);
        pos[1] = ent->matrix.t[1] + FIXED((RngNext() & 0xFF) - 0x80);
        node = ParticleSpawn(SHEET_EXPLOSION, pos, vel, 0);
        if (node != NULL) {
            node->color.c.step[0] = -5;
            node->color.c.step[1] = -5;
            node->color.c.step[2] = -5;
            node->accelY = 0x4000;
            node->sprite->scale = RngRange(5, 20);
        }
    }
}

void FreefallBubbleUpdate(Particle* node) {
    if (node->z < -FIXED(6400)) {
        ParticleFree(node);
    } else {
        node->x -= g_FreefallPositionDelta[0] >> 1;
        node->y -= g_FreefallPositionDelta[1] >> 1;
    }
}

// `delta` is not read: FreefallBubbleUpdate takes g_FreefallPositionDelta
// itself.
void FreefallBubbleSpawn(s32* delta) {
    s32 vel[3];
    s32 pos[3];
    Particle* node;

    if (--g_FreefallBubbleTimer > 0) {
        return;
    }
    vel[0] = 0;
    vel[1] = 0;
    vel[2] = -FIXED(64);
    pos[0] = FIXED(g_RideViewOrigin[0] + g_RidePosition[0] +
                   ((RngNext() & 0x1FF) - 0x100));
    pos[1] = FIXED(g_RideViewOrigin[1] + g_RidePosition[1] +
                   ((RngNext() & 0x1FF) - 0x100));
    pos[2] = FIXED(g_RideViewOrigin[2] + 1500);
    node =
        ParticleSpawn(SHEET_BUBBLE, pos, vel, PARTICLE_LOOP | PARTICLE_NO_LIFE);
    if (node != NULL) {
        node->sprite->scale = 5;
        node->color.c.r = 128;
        node->color.c.g = 128;
        node->color.c.b = 128;
        node->update = FreefallBubbleUpdate;
    }
    g_FreefallBubbleTimer = 5;
}

void FreefallHitBurstSpawn(Entity* ent, s16 r, s16 g, s16 b) {
    s32 vel[3];
    s32 pos[3];
    Particle* node;
    s32 i;

    pos[0] = ent->matrix.t[0];
    pos[1] = ent->matrix.t[1];
    pos[2] = ent->matrix.t[2];
    for (i = 0; i < 6; i++) {
        vel[0] = FIXED(RngRange(-50, 50));
        vel[1] = FIXED(RngRange(-32, 32));
        vel[2] = FIXED(RngRange(-50, 50));
        node = ParticleSpawn(SHEET_BURST, pos, vel, 0);
        if (node != NULL) {
            node->color.c.r = r;
            node->color.c.g = g;
            node->color.c.b = b;
            node->accelY = 0x4000;
            node->sprite->scale = RngRange(2, 76);
        }
    }
}

// The next record of the track's segment lists, which repeat. One with part 0
// is kept as the ending record and, unless the track is being filled, skipped.
// With g_FreefallEnding set, the wide records (radius over 300) give way to the
// one after the ending record 8 times, to the ending record once, and then to
// the one after it for good.
FreefallSegment* FreefallNextSegment(void) {
    FreefallSegment* segment;

    do {
        segment =
            (FreefallSegment*)(g_FreefallSegmentList[g_FreefallRecordIndex++] +
                               g_FreefallScriptBase);
        if (g_FreefallSegmentList[g_FreefallRecordIndex] == 0) {
            if (g_FreefallSegmentLists[g_FreefallListIndex] == 0) {
                g_FreefallListIndex = 0;
            }
            g_FreefallRecordIndex = 0;
            g_FreefallSegmentList =
                (s32*)(g_FreefallSegmentLists[g_FreefallListIndex++] +
                       g_FreefallScriptBase);
        }
        if (segment->part == 0) {
            g_FreefallEndingSegment = segment;
        }
    } while (segment->part == 0 && g_FreefallTrackFilling == 0);
    if (g_FreefallEnding == 1 && segment->radius > 300) {
        if (g_FreefallEndingCountdown == 0) {
            g_FreefallEndingCountdown = 10;
        }
        if (g_FreefallEndingCountdown != 2) {
            segment = g_FreefallEndingSegment + 1;
            if (g_FreefallEndingCountdown > 2) {
                g_FreefallEndingCountdown--;
            }
        } else {
            segment = g_FreefallEndingSegment;
            g_FreefallEndingCountdown = 1;
        }
    }
    if (segment->obstacleType >= 0 || segment->radius < 300) {
        g_FreefallClearSegments = 0;
    } else {
        g_FreefallClearSegments++;
    }
    return segment;
}

void FreefallTrackReset(void) {
    s32 i;
    EntityData* data;

    for (i = 0; i < FREEFALL_SEGMENT_COUNT; i++) {
        if (g_FreefallPickups[i] != NULL) {
            data = g_FreefallPickups[i]->data;
            data->flags.half[0] |= ENTITY_REMOVE | ENTITY_HIDDEN;
        }
        g_FreefallPickups[i] = NULL;
        g_FreefallSegmentOffsets[i] = i * FREEFALL_SEGMENT_LENGTH;
    }
    g_FreefallSegmentOffsets[FREEFALL_SEGMENT_COUNT] =
        FREEFALL_SEGMENT_COUNT * FREEFALL_SEGMENT_LENGTH;
    g_FreefallListIndex = 0;
    g_FreefallRecordIndex = 0;
    if (g_FreefallSegmentLists != NULL) {
        g_FreefallSegmentList =
            (s32*)(g_FreefallSegmentLists[g_FreefallListIndex++] +
                   g_FreefallScriptBase);
    }
    g_FreefallTrackFilling = 1;
    g_FreefallRecycleIndex = 0;
    g_FreefallBubbleTimer = 0;
}

void FreefallTrackCreate(void) {
    s32 i;
    Entity* ent;
    EntityData* data;

    //! @bug None of these HeapAllocTop blocks is checked for NULL.
    g_FreefallSegmentOffsets =
        HeapAllocTop((FREEFALL_SEGMENT_COUNT + 1) * sizeof(s32));
    g_FreefallSegments =
        HeapAllocTop(FREEFALL_SEGMENT_COUNT * sizeof(FreefallSegment*));
    g_FreefallSegmentParts = HeapAllocTop(FREEFALL_SEGMENT_COUNT * sizeof(s16));
    g_FreefallPickups = HeapAllocTop(FREEFALL_SEGMENT_COUNT * sizeof(Entity*));
    g_FreefallPickupOffsets =
        HeapAllocTop(FREEFALL_SEGMENT_COUNT * 4 * sizeof(s16));
    g_FreefallSegmentLists = NULL;
    g_FreefallScriptBase = 0;
    for (i = 0; i < FREEFALL_SEGMENT_COUNT; i++) {
        //! @bug ActorCreate can return NULL (no free node or heap); it is used
        //! unchecked.
        ent = ActorCreate(ACTOR_CLASS_TUBEA, 0);
        data = ent->data;
        data->unk160[FREEFALL_SEGMENT_VAR_INDEX] = i;
        data->flags.half[0] |= ENTITY_NO_CULL;
        data->props.flags &= ~(PROPS_COLLIDABLE | PROPS_ON_PATH);
        data->pathState.x = FIXED(g_RideViewOrigin[0]);
        data->pathState.y = FIXED(g_RideViewOrigin[1] - 400);
        g_FreefallPickups[i] = NULL;
        g_FreefallSegmentParts[i] = -1;
        EntityPartsHideAll(ent);
    }
}

void FreefallBodyReset(FreefallBody* body) {
    body->hitBy = NULL;
    body->x = 0;
    body->y = 0;
    body->z = 500;
    body->velX = 0;
    body->velY = 0;
    body->unk18 = 0;
    body->hitBoxes = 0;
    body->unk40 = -1;
    body->turnsX = 0;
    body->turnsZ = 0;
    body->angleX = 0;
    body->turnRateX = 0;
    body->angleZ = 0;
    body->turnRateZ = 0;
    body->dead = 0;
    body->entering = 1;
    body->thrownFrames = 0;
    body->recoilFrames = 0;
    body->targetZ = 500;
    body->tubeRadius = 0;
    body->segment = 0;
    body->collided = 0;
    body->lungeSide = FREEFALL_LUNGE_NONE;
}

void FreefallEnemyReset(void) {

    EntityData* data;

    EntityPartsHideAll(g_FreefallEnemy);
    data = g_FreefallEnemy->data;
    data->props.rot[0].angle = 0x300;
    data->props.hitPoints = 999;
    data->props.facing = 0;
    g_FreefallEnemyDodging = 0;
    data->props.flags |= PROPS_COLLIDABLE;
    data->flags.half[0] &= ~ENTITY_HIDDEN;

    g_FreefallEnemyAttackTimer = FREEFALL_ENEMY_ATTACK_DELAY;
    g_FreefallSegmentAhead = -1;
    FreefallBodyReset(&g_FreefallEnemyBody);
    g_FreefallEnemyBody.isEnemy = 1;
    g_FreefallEnemyBody.z = -4000;
    //! @bug FreefallBodyReset has just zeroed tubeRadius: the target starts at
    //! 0, 0 and not at a random place.
    g_FreefallEnemyWanderTarget[0] = RngRange(
        -g_FreefallEnemyBody.tubeRadius, g_FreefallEnemyBody.tubeRadius);
    g_FreefallEnemyWanderTarget[1] = RngRange(
        -g_FreefallEnemyBody.tubeRadius, g_FreefallEnemyBody.tubeRadius);
    g_FreefallEnemyWanderTarget[2] = 0;
    D_8007791C = -1;
    g_FreefallEnemyLungeVoice = 0;
    if (g_ScriptGlobals.vars.rideConfig == 0) {
        g_FreefallEnemiesLeft = 3;
    } else {
        g_FreefallEnemiesLeft = 5;
    }
    ENTITY_SET_CLIP(data, FREEFALL_ENEMY_CLIP_IDLE);
}

void FreefallObstacleCreate(s32 index) {
    FreefallSegment* segment = g_FreefallSegments[index];
    s32 type;
    Entity* ent;
    EntityData* data;

    type = segment->obstacleType;
    //! @bug Lets 16 through, one past the table: it reads the low half of
    //! s_RideRoutines[0].
    if (type < 0 || type > 16) {
        type = 0;
    }
    ent = ActorCreate(s_FreefallObstacleClasses[type], 0);
    if (ent != NULL) {
        data = ent->data;
        data->unk160[FREEFALL_OBSTACLE_VAR_SEGMENT] = index;
        data->unk160[FREEFALL_OBSTACLE_VAR_PASSED] = 0;
        data->unk160[FREEFALL_OBSTACLE_VAR_OFFSET_Z] = 0;
        data->props.flags &= ~PROPS_ON_PATH;
        data->props.rot[2].angle = segment->obstacleAngle;
        if (g_FreefallTrackFilling == 1) {
            data->props.rot[2].angle +=
                ((g_FreefallSegmentOffsets[FREEFALL_SEGMENT_COUNT - 1] -
                  g_FreefallSegmentOffsets[index]) /
                 48) *
                segment->obstacleSpin;
        }
    }
}

void FreefallReset(void) {
    EntityData* data;

    EntityPartsShowAll(g_FreefallPlayer);
    data = g_FreefallPlayer->data;
    data->props.rot[1].angle = 0x154;
    data->props.hitPoints = 999;
    data->props.facing = 0;
    g_RideRestartTimer = 0;
    data->props.flags |= PROPS_COLLIDABLE;
    data->flags.half[0] &= ~ENTITY_HIDDEN;
    memset(g_RideLivesDigits, 0, sizeof(g_RideLivesDigits));
    memset(&g_RidePlayerGauge, 0, sizeof(g_RidePlayerGauge));
    memset(g_FreefallEnemyDigits, 0, sizeof(g_FreefallEnemyDigits));
    memset(&g_RideEnemyGauge, 0, sizeof(g_RideEnemyGauge));
    g_RideFrameCount = 0;
    g_RideViewOrigin[0] = 0;
    g_RideViewOrigin[1] = 224;
    g_RideViewOrigin[2] = -5504;
    g_RidePosition[0] = 0;
    g_RidePosition[1] = -400;
    g_RidePosition[2] = -404;
    g_FreefallPlayerEasedHealth = 0;
    g_FreefallEnemyEasedHealth = 0;
    g_FreefallPlayerHealthRiseTimer = 0;
    g_FreefallEnemyHealthRiseTimer = 0;
    g_FreefallEnding = 0;
    g_FreefallEndingIndex = -1;
    g_FreefallContactRumble = 0;
    g_FreefallEndingCountdown = 0;
    g_FreefallEndingApproach = 0;
    FreefallBodyReset(&g_FreefallPlayerBody);
    g_FreefallPlayerBody.isEnemy = 0;
    g_FreefallPlayerBody.x = -278;
    g_FreefallPlayerBody.y = 650;
    g_FreefallPlayerBody.z = 500;
    g_FreefallShakeX = 0;
    g_FreefallShakeY = 0;
    g_FreefallShakeTimer = 0;
    g_FreefallFrameCount = 0;
    g_FreefallHold = FREEFALL_HOLD_NONE;
    g_FreefallAmbientSegment = 0;
    g_RideSpeed = 0;
    g_RideBobPhase = 0;
    g_FreefallTrackState = 1;
    ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_ENTER_WAIT);
    g_FreefallAmbientSound = -1;
    g_FreefallAmbientVolume = 0;
    g_FreefallAmbientVoice = 0;
    g_RideLastAction = -1;
    g_FreefallGrabTimer = 0;
    g_FreefallPushTimer = 0;
    g_FreefallPickupTimer = (RngNext() & 0x20) + 16;
    g_FreefallBubbleTimer = 5;
    FreefallTrackReset();
    FreefallEnemyReset();
    g_RideHelpActor = NULL;
}

void FreefallInit(ScriptCtx* ctx) {
    EntityData* data;

    g_FreefallPlayer = ctx->entity;
    if (g_ScriptGlobals.vars.rideConfig == 0) {
        g_RideConfig = &g_FreefallConfigLevel5;
    } else if (g_ScriptGlobals.vars.rideConfig == 1) {
        g_RideConfig = &g_FreefallConfigLevel11;
    }
    SetFogNearFar(10000, 15000, 261);
    SetFarColor(0, 0, 0);
    BgColorSet(0, 0, 0);
    FreefallTrackCreate();
    //! @bug ActorCreate can return NULL (no free node or heap); it is used
    //! unchecked here (by FreefallReset) and in the call below.
    g_FreefallEnemy = ActorCreate(ACTOR_CLASS_GEARGUY, 0);
    FreefallReset();
    g_RideHelpActor = ActorCreate(ACTOR_CLASS_HELP, 2);
    data = g_RideHelpActor->data;
    data->props.flags &= ~(PROPS_COLLIDABLE | PROPS_ON_PATH);
    data->flags.half[0] |= ENTITY_NO_CULL;
}

// Keeps a point inside the tube, an octagon of radius tubeRadius; returns 1 if
// it was outside.
s32 FreefallClampToTube(FreefallBody* body, s32* x, s32* y) {
    s32 clamped;
    s32 lo;
    s32 hi;
    s32 swapped;
    s32 mag;
    s32 limit;

    clamped = 0;
    if (*x > *y) {
        lo = *y;
        hi = *x;
        swapped = 0;
    } else {
        hi = *y;
        lo = *x;
        swapped = 1;
    }
    if (lo > body->tubeRadius) {
        lo = body->tubeRadius;
        clamped = 1;
    } else if (lo < -body->tubeRadius) {
        lo = -body->tubeRadius;
        clamped = 1;
    }
    mag = ABS(lo);
    if (mag < body->tubeDiagonal) {
        limit = body->tubeRadius - ((mag * body->tubeSlopeNear) >> 12);
    } else {
        limit = body->tubeDiagonal -
                (((mag - body->tubeDiagonal) * body->tubeSlopeFar) >> 12);
    }
    if (hi >= limit) {
        hi = limit;
        clamped = 1;
    } else if (hi <= -limit) {
        hi = -limit;
        clamped = 1;
    }
    if (!swapped) {
        *y = lo;
        *x = hi;
    } else {
        *y = hi;
        *x = lo;
    }
    return clamped;
}

// One frame of a falling body: speed, the tube's wall, the spins after a hit
// and the ease toward targetZ; with `takesHits`, the obstacle boxes it touched.
void FreefallBodyUpdate(FreefallBody* body, s32 takesHits) {
    // Two words are used; the ROM's frame has room for three.
    s32 pos[3];
    s32 diff;

    body->collided = 0;
    body->x += body->velX >> 3;
    body->y += body->velY >> 3;
    if (body->thrownFrames > 0) {
        body->thrownFrames--;
    }
    if (!body->entering) {
        pos[0] = body->x;
        pos[1] = body->y;
        if (FreefallClampToTube(body, &pos[0], &pos[1])) {
            body->collided |= FREEFALL_COLLIDED_WALL;
        }
        body->x += (pos[0] - body->x) >> 3;
        body->y += (pos[1] - body->y) >> 3;
        if (body->turnsX != 0) {
            body->angleX += body->turnRateX;
            if ((body->angleX & 0xFFF) == 0) {
                body->turnsX--;
                if (body->turnsX == 0) {
                    body->turnRateX = 0;
                }
            }
        }
        if (body->turnsZ != 0) {
            body->angleZ += body->turnRateZ;
            if ((body->angleZ & 0xFFF) == 0) {
                body->turnsZ--;
                if (body->turnsZ == 0) {
                    body->turnRateZ = 0;
                }
            }
        }
        if (!body->dead) {
            if (body->recoilFrames > 0) {
                diff = body->z - (body->targetZ - 500);
                if (diff > 20) {
                    body->z -= 20;
                } else if (diff < -20) {
                    body->z += 20;
                } else {
                    body->z = body->targetZ - 500;
                }
                body->recoilFrames--;
            } else {
                diff = body->z - body->targetZ;
                if (diff > 20) {
                    body->z -= 20;
                } else if (diff < -20) {
                    body->z += 20;
                } else {
                    body->z = body->targetZ;
                }
            }
        }
    } else {
        body->z += 5;
    }
    if (takesHits == 1) {
        if (body->hitBoxes != 0 && body->turnRateX == 0 &&
            body->turnRateZ == 0) {
            body->collided |= FREEFALL_COLLIDED_OBSTACLE;
            SfxPlayVoice(
                g_FreefallSegments[body->hitBy
                                       ->unk160[FREEFALL_OBSTACLE_VAR_SEGMENT]]
                    ->hitSound,
                SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
            if (!g_FreefallPlayerBody.dead && !g_FreefallEnemyBody.dead) {
                body->recoilFrames = 20;
            }
            if (body == &g_FreefallPlayerBody) {
                if (g_FreefallEnemyBody.recoilFrames >= 2) {
                    g_FreefallEnemyBody.recoilFrames = 1;
                    g_FreefallEnemyAttackTimer = FREEFALL_ENEMY_ATTACK_DELAY;
                }
            } else if (g_FreefallPlayerBody.recoilFrames >= 2) {
                g_FreefallPlayerBody.recoilFrames = 1;
            }
        }
        switch (body->hitBoxes) {
        case 3:
            body->turnsX = 2;
            body->turnRateX = 0x100;
            break;
        case 2:
        case 6:
            body->turnsZ = 2;
            body->turnRateZ = 0x100;
            break;
        case 1:
        case 5:
        case 7:
            body->turnsZ = 2;
            body->turnRateZ = -0x100;
            break;
        case 4:
            body->turnsX = 2;
            body->turnRateX = -0x100;
            break;
        }
    }
    body->hitBoxes = 0;
}

// Also places the enemy's actor once the last enemy is dead.
static inline void FreefallPlayerPoseSet(EntityData* data) {
    data->pathState.x =
        FIXED(
            g_RideViewOrigin[0] + g_RidePosition[0] + g_FreefallPlayerBody.x) +
        (g_SinCosTable[g_RideBobPhase] >> 12);
    data->pathState.y =
        FIXED(
            g_RideViewOrigin[1] + g_RidePosition[1] + g_FreefallPlayerBody.y) +
        (g_SinCosTable[(g_RideBobPhase * 2) & 0xFFE] >> 11);
    data->pathState.z = FIXED(g_RideViewOrigin[2] + g_FreefallPlayerBody.z);
    data->props.rot[0].angle = g_FreefallPlayerBody.angleX + 0x400;
    data->props.rot[2].angle = g_FreefallPlayerBody.angleZ;
}

static inline void FreefallBodySpinOffWall(FreefallBody* body) {
    if (body->x > 0) {
        body->turnsZ = 2;
        body->turnRateZ = -0x100;
    } else {
        body->turnsZ = 2;
        body->turnRateZ = 0x100;
    }
}

static inline void FreefallBodySpinStop(FreefallBody* body) {
    body->turnsZ = 0;
    body->turnRateZ = 0;
    body->angleZ = 0;
    body->turnsX = 0;
    body->turnRateX = 0;
    body->angleX = 0;
}

// Also sets the depth each body eases to.
static inline void FreefallTrackStateUpdate(EntityData* data) {
    if (g_FreefallClearSegments >= FREEFALL_SEGMENT_COUNT) {
        g_FreefallTrackState = 1;
        g_FreefallPlayerBody.targetZ = 500;
        g_FreefallEnemyBody.targetZ = 500;
    } else if (g_FreefallHold == FREEFALL_HOLD_NONE &&
               g_FreefallPlayerBody.recoilFrames == 0 &&
               g_FreefallEnemyBody.recoilFrames == 0 &&
               g_FreefallPlayerBody.thrownFrames == 0 &&
               g_FreefallEnemyBody.thrownFrames == 0) {
        g_FreefallTrackState = 2;
        if (data->props.clipRequest == FREEFALL_PLAYER_CLIP_GRAB_REACH) {
            g_FreefallEnemyBody.targetZ = 1000;
            g_FreefallPlayerBody.targetZ = 1000;
        } else {
            g_FreefallPlayerBody.targetZ = 200;
            g_FreefallEnemyBody.targetZ = 1400;
        }
        g_FreefallEnemyAttackTimer = FREEFALL_ENEMY_ATTACK_DELAY;
    }
}

static inline void FreefallPlayerPushUpdate(EntityData* data) {
    g_FreefallPushTimer++;
    if (!(g_Pads[0].defaultButtons & BUTTON_SQUARE) ||
        g_FreefallPlayerBody.tubeRadius < 300) {
        g_FreefallHold = FREEFALL_HOLD_NONE;
        if (g_FreefallPlayerBody.tubeRadius > 300) {
            g_FreefallPlayerBody.velX = -g_FreefallPlayerBody.velX >> 2;
            if (g_FreefallPushTimer < 300) {
                g_FreefallEnemyBody.thrownFrames = 100;
                RIDE_SMALL_MOTOR(127, 1);
                RIDE_BIG_MOTOR(120, 1);
            }
        } else {
            g_FreefallPushTimer = 1000;
        }
        if (g_FreefallPlayerBody.lungeSide == FREEFALL_LUNGE_LEFT) {
            if (g_FreefallPushTimer < 300) {
                g_FreefallEnemyBody.velX = 1024;
            }
            ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_LUNGE_LEFT_END);
            g_FreefallPlayerBody.lungeSide = FREEFALL_LUNGE_NONE;
        } else if (g_FreefallPlayerBody.lungeSide == FREEFALL_LUNGE_RIGHT) {
            if (g_FreefallPushTimer < 300) {
                g_FreefallEnemyBody.velX = -1024;
            }
            ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_LUNGE_RIGHT_END);
            g_FreefallPlayerBody.lungeSide = FREEFALL_LUNGE_NONE;
        }
    } else if (g_FreefallPushTimer > 200) {
        g_FreefallHold = FREEFALL_HOLD_NONE;
        g_FreefallPlayerBody.velX = -g_FreefallPlayerBody.velX >> 2;
        if (g_FreefallPlayerBody.lungeSide == FREEFALL_LUNGE_LEFT) {
            ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_LUNGE_LEFT_END);
            g_FreefallPlayerBody.lungeSide = FREEFALL_LUNGE_NONE;
        }
        if (g_FreefallPlayerBody.lungeSide == FREEFALL_LUNGE_RIGHT) {
            ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_LUNGE_RIGHT_END);
            g_FreefallPlayerBody.lungeSide = FREEFALL_LUNGE_NONE;
        }
    } else if (data->props.clipRequest == FREEFALL_PLAYER_CLIP_LUNGE_RIGHT) {
        ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_PUSH_RIGHT);
    } else if (data->props.clipRequest == FREEFALL_PLAYER_CLIP_LUNGE_LEFT) {
        ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_PUSH_LEFT);
    }
}

static inline void FreefallEnemyPushUpdate(void) {
    g_FreefallPushTimer++;
    if (g_FreefallEnemyBody.tubeRadius < 300) {
        g_FreefallEnemyAttackTimer = FREEFALL_ENEMY_ATTACK_DELAY;
        g_FreefallHold = FREEFALL_HOLD_NONE;
        g_FreefallPushTimer = 1000;
    } else if (g_FreefallPushTimer >= 36) {
        g_FreefallEnemyAttackTimer = FREEFALL_ENEMY_ATTACK_DELAY;
        g_FreefallPlayerBody.thrownFrames = 100;
        g_FreefallHold = FREEFALL_HOLD_NONE;
        g_FreefallEnemyBody.velX = -g_FreefallEnemyBody.velX >> 2;
        if (!(g_Pads[0].defaultButtons & BUTTON_SQUARE)) {
            g_FreefallPushTimer = 0;
        }
        if (g_FreefallEnemyBody.x > g_FreefallPlayerBody.x) {
            g_FreefallPlayerBody.velX = 1024;
        } else {
            g_FreefallPlayerBody.velX = -1024;
        }
    }
}

static inline void FreefallPlayerLungeUpdate(EntityData* data) {
    if ((g_Pads[0].defaultButtons & BUTTON_SQUARE) &&
        g_FreefallPushTimer < 50) {
        if (g_FreefallPlayerBody.lungeSide == FREEFALL_LUNGE_NONE) {
            g_FreefallPushTimer = 0;
            if (g_FreefallPlayerBody.x > g_FreefallEnemyBody.x) {
                ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_LUNGE_LEFT_START);
                g_FreefallPlayerBody.lungeSide = FREEFALL_LUNGE_LEFT;
            } else {
                ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_LUNGE_RIGHT_START);
                g_FreefallPlayerBody.lungeSide = FREEFALL_LUNGE_RIGHT;
            }
        }
        g_FreefallPushTimer++;
    } else if (g_FreefallPlayerBody.lungeSide == FREEFALL_LUNGE_LEFT) {
        ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_LUNGE_LEFT_END);
        g_FreefallPlayerBody.lungeSide = FREEFALL_LUNGE_NONE;
    } else if (g_FreefallPlayerBody.lungeSide == FREEFALL_LUNGE_RIGHT) {
        ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_LUNGE_RIGHT_END);
        g_FreefallPlayerBody.lungeSide = FREEFALL_LUNGE_NONE;
    } else if (data->props.clipRequest == FREEFALL_PLAYER_CLIP_PUSHED ||
               data->props.clipRequest == FREEFALL_PLAYER_CLIP_GRAB_HOLD) {
        ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_IDLE);
    }
    if (!(g_Pads[0].defaultButtons & BUTTON_SQUARE)) {
        g_FreefallPushTimer = 0;
    }
}

// The held body follows the holder, unless the wall stops it: then it leads.
static inline void FreefallHeldBodyMove(void) {
    if (g_FreefallHold == FREEFALL_HOLD_GRAB ||
        g_FreefallHold == FREEFALL_HOLD_PLAYER_PUSH) {
        if (g_FreefallEnemyBody.collided & FREEFALL_COLLIDED_WALL) {
            g_FreefallPlayerBody.x =
                g_FreefallEnemyBody.x - g_FreefallHoldOffset[0];
            g_FreefallPlayerBody.y =
                g_FreefallEnemyBody.y - g_FreefallHoldOffset[1];
            g_FreefallPlayerBody.z =
                g_FreefallEnemyBody.z - g_FreefallHoldOffset[2];
        } else {
            g_FreefallEnemyBody.x =
                g_FreefallPlayerBody.x + g_FreefallHoldOffset[0];
            g_FreefallEnemyBody.y =
                g_FreefallPlayerBody.y + g_FreefallHoldOffset[1];
            g_FreefallEnemyBody.z =
                g_FreefallPlayerBody.z + g_FreefallHoldOffset[2];
        }
        g_FreefallEnemyBody.velX = g_FreefallPlayerBody.velX;
        g_FreefallEnemyBody.velY = g_FreefallPlayerBody.velY;
        g_FreefallEnemyBody.unk18 = g_FreefallPlayerBody.unk18;
    } else if (g_FreefallHold == FREEFALL_HOLD_ENEMY_PUSH) {
        if (g_FreefallPlayerBody.collided & FREEFALL_COLLIDED_WALL) {
            g_FreefallEnemyBody.x =
                g_FreefallPlayerBody.x - g_FreefallHoldOffset[0];
            g_FreefallEnemyBody.y =
                g_FreefallPlayerBody.y - g_FreefallHoldOffset[1];
            g_FreefallEnemyBody.z =
                g_FreefallPlayerBody.z - g_FreefallHoldOffset[2];
        } else {
            g_FreefallPlayerBody.x =
                g_FreefallEnemyBody.x + g_FreefallHoldOffset[0];
            g_FreefallPlayerBody.y =
                g_FreefallEnemyBody.y + g_FreefallHoldOffset[1];
            g_FreefallPlayerBody.z =
                g_FreefallEnemyBody.z + g_FreefallHoldOffset[2];
        }
        g_FreefallPlayerBody.velX = g_FreefallEnemyBody.velX;
        g_FreefallPlayerBody.velY = g_FreefallEnemyBody.velY;
        g_FreefallPlayerBody.unk18 = g_FreefallEnemyBody.unk18;
    }
}

// Also his death, which takes the life.
static inline void FreefallPlayerHealthUpdate(EntityData* data) {
    s32 delta;

    if (!g_FreefallPlayerBody.dead) {
        if (!g_FreefallPlayerBody.entering && data->props.hitPoints <= 0) {
            SfxPlayVoice(SOUND_FREEFALL_WEX_FALL, SFX_VOLUME_FULL,
                         SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
            g_FreefallHold = FREEFALL_HOLD_NONE;
            g_FreefallContactRumble = 0;
            g_ScriptGlobals.vars.lives--;
            data->props.flags &= ~PROPS_COLLIDABLE;
            g_FreefallPlayerBody.dead = 1;
            g_FreefallEnemyBody.recoilFrames = 0;
        } else {
            delta = ((s16)(data->props.hitPoints / 10) -
                     g_FreefallPlayerEasedHealth) >>
                    3;
            g_FreefallPlayerEasedHealth += delta;
            if (delta > 0) {
                g_FreefallPlayerHealthRiseTimer = 60;
            }
            if (g_FreefallPlayerHealthRiseTimer > 0) {
                g_FreefallPlayerHealthRiseTimer--;
            }
        }
    }
}

static inline void FreefallMotorsUpdate(void) {
    if (g_RideSmallMotorTimer == 0) {
        PadSetSmallMotor(0, 0);
        g_RideSmallMotorLevel = 0;
    } else {
        PadSetSmallMotor(0, (u8)g_RideSmallMotorLevel);
        g_RideSmallMotorTimer--;
    }
    if (g_RideBigMotorTimer == 0) {
        PadSetBigMotor(0, 0);
        g_RideBigMotorLevel = 0;
    } else {
        PadSetBigMotor(0, (u8)g_RideBigMotorLevel);
        g_RideBigMotorTimer--;
    }
}

static inline void FreefallAmbientVoiceUpdate(void) {
    if (g_FreefallAmbientVoice == 0 ||
        g_FreefallAmbientSound !=
            g_FreefallSegments[g_FreefallAmbientSegment]->ambientSound) {
        g_FreefallAmbientSound =
            g_FreefallSegments[g_FreefallAmbientSegment]->ambientSound;
        g_FreefallAmbientVoice =
            SfxPlayVoice(g_FreefallAmbientSound, g_FreefallAmbientVolume,
                         SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
    } else {
        SfxVoiceUpdate(
            g_FreefallAmbientVoice, g_FreefallAmbientSound,
            g_FreefallAmbientVolume, SFX_PAN_CENTER, SFX_PITCH_NORMAL);
    }
}

// With cross still held, 1000 blocks a new grab until it is released.
static inline void FreefallGrabRelease(void) {
    if (g_FreefallHold == FREEFALL_HOLD_GRAB) {
        g_FreefallHold = FREEFALL_HOLD_NONE;
        g_FreefallEnemyBody.recoilFrames = 20;
        g_FreefallEnemyAttackTimer = FREEFALL_ENEMY_ATTACK_DELAY;
    }
    if (!(g_Pads[0].defaultButtons & BUTTON_CROSS)) {
        g_FreefallGrabTimer = 0;
    } else {
        g_FreefallGrabTimer = 1000;
    }
}

// Also ends his entry.
static inline void FreefallPlayerClipUpdate(EntityData* data, s32 dir) {
    if (!g_FreefallEnemyBody.dead &&
        ((data->props.clipRequest == FREEFALL_PLAYER_CLIP_IDLE &&
          g_RideLastAction != dir) ||
         (data->animFlags & ANIM_ENDED))) {
        if (g_FreefallPlayerBody.y > 500) {
            ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_ENTER_WAIT);
        } else {
            ENTITY_SET_CLIP(
                data, s_FreefallPlayerClips[data->props.clipRequest * 8 + dir]);
            if (data->props.clipRequest == FREEFALL_PLAYER_CLIP_ENTER_END) {
                g_FreefallPlayerBody.entering = 0;
            } else if (
                data->props.clipRequest == FREEFALL_PLAYER_CLIP_ENTER_JUMP) {
                SfxPlayVoice(SOUND_FREEFALL_HERE_WE_GO, SFX_VOLUME_FULL,
                             SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
            }
        }
    }
}

static inline void FreefallPlayerThrownHit(Entity* ent, EntityData* data) {
    EntityApplyDamage(data, -150);
    FreefallSparksSpawn(ent, &g_FreefallPlayerBody);
    SfxPlayVoice(SOUND_FREEFALL_BODY_WALL_1, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                 SFX_NOT_POSITIONAL);
    SfxPlayVoice(SOUND_FREEFALL_BODY_WALL_2, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                 SFX_NOT_POSITIONAL);
    SfxPlayVoice(SOUND_FREEFALL_BODY_HIT_1, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                 SFX_NOT_POSITIONAL);
    SfxPlayVoice(SOUND_FREEFALL_BODY_HIT_2, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                 SFX_NOT_POSITIONAL);
    SfxPlayVoice(SOUND_FREEFALL_BEAM_HIT, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                 SFX_NOT_POSITIONAL);
    SfxPlayVoice(0xAC, SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
}

static inline void FreefallPlayerScrapeUpdate(Entity* ent, EntityData* data) {
    if (g_FreefallHold == FREEFALL_HOLD_ENEMY_PUSH &&
        !g_FreefallPlayerBody.dead) {
        EntityApplyDamage(data, -5);
        if (!(g_RideFrameCount & 7)) {
            FreefallSparksSpawn(ent, &g_FreefallPlayerBody);
        }
        RIDE_BIG_MOTOR(200, 3);
    }
    if (g_FreefallPlayerBody.scrapeVoice == 0) {
        g_FreefallPlayerBody.scrapeVoice =
            SfxPlayVoice(SOUND_FREEFALL_BODY_SCRAPE_LOOP, SFX_VOLUME_FULL,
                         SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
        RIDE_BIG_MOTOR(200, 3);
    } else {
        g_FreefallPlayerBody.scrapeFrames++;
        SfxVoiceUpdate(
            g_FreefallPlayerBody.scrapeVoice, SOUND_FREEFALL_BODY_SCRAPE_LOOP,
            0x1FFF, SFX_PAN_CENTER, SFX_PITCH_NORMAL);
    }
    if (g_FreefallTouching == 1 &&
        data->props.clipRequest < FREEFALL_PLAYER_CLIP_SCRAPE_RIGHT) {
        if (g_FreefallPlayerBody.x > 0) {
            ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_SCRAPE_RIGHT_START);
        } else {
            ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_SCRAPE_LEFT_START);
        }
    }
}

static inline void FreefallPlayerBounce(void) {
    s32 sound = 0;

    switch (RngNext() & 3) {
    case 0:
        sound = SOUND_FREEFALL_BOUNCE_1;
        break;

    case 1:
        sound = SOUND_FREEFALL_BOUNCE_2;
        break;

    case 2:
        sound = SOUND_FREEFALL_BOUNCE_3;
        break;

    case 3:
        sound = SOUND_FREEFALL_BOUNCE_4;
        break;
    }
    SfxPlayVoice(sound, SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
    g_FreefallPlayerBody.velX = -g_FreefallPlayerBody.x >> 3;
    g_FreefallPlayerBody.velY = -g_FreefallPlayerBody.y >> 3;
}

static inline void FreefallPlayerWallUpdate(Entity* ent, EntityData* data) {
    if ((g_FreefallEnemyBody.scrapeVoice == 0 || g_FreefallTouching == 0) &&
        !g_FreefallEnemyBody.dead) {
        if (g_FreefallPlayerBody.tubeRadius > 300) {
            if (g_FreefallHold == FREEFALL_HOLD_NONE ||
                g_FreefallHold == FREEFALL_HOLD_ENEMY_PUSH) {
                if (g_FreefallPlayerBody.thrownFrames > 0 ||
                    g_FreefallPlayerBody.scrapeFrames >= 25) {
                    if (g_FreefallPlayerBody.thrownFrames > 0) {
                        FreefallPlayerThrownHit(ent, data);
                    }
                    if (g_FreefallHold == FREEFALL_HOLD_ENEMY_PUSH) {
                        g_FreefallHold = FREEFALL_HOLD_NONE;
                        g_FreefallPushTimer = 1000;
                    }
                    g_FreefallPlayerBody.thrownFrames = 0;
                    g_FreefallPlayerBody.scrapeFrames = 0;
                    g_FreefallPlayerBody.recoilFrames = 20;
                    FreefallBodySpinOffWall(&g_FreefallPlayerBody);
                } else {
                    FreefallPlayerScrapeUpdate(ent, data);
                }
            }
        }
        if (g_FreefallHold != FREEFALL_HOLD_ENEMY_PUSH) {
            if (g_FreefallPlayerBody.tubeRadius > 300) {
                FreefallPlayerBounce();
            }
        }
    }
}

static inline void FreefallPlayerObstacleHit(EntityData* data) {
    if (g_FreefallHold != FREEFALL_HOLD_GRAB) {
        if (g_FreefallHold != FREEFALL_HOLD_NONE) {
            g_FreefallEnemyBody.recoilFrames = 20;
            g_FreefallHold = FREEFALL_HOLD_NONE;
            g_FreefallPushTimer = 1000;
        }
        if (!g_FreefallPlayerBody.dead && !g_FreefallEnemyBody.dead) {
            EntityApplyDamage(data, -150);
        }
    } else {
        ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_GRAB_END);
        g_FreefallEnemyBody.recoilFrames = 20;
        g_FreefallHold = FREEFALL_HOLD_NONE;
        g_FreefallPlayerBody.hitBoxes = 0;
        g_FreefallPushTimer = 1000;
        g_FreefallGrabTimer = 1000;
        FreefallBodySpinStop(&g_FreefallPlayerBody);
    }
}

// After his death or any enemy's, not only the last one's.
static inline void FreefallPlayerEndingUpdate(Entity* ent, EntityData* data) {
    if (g_FreefallEnemiesLeft == 0) {
        g_FreefallPlayerBody.velX = 0;
        g_FreefallPlayerBody.velY = 0;
    }
    g_FreefallGrabTimer = 1000;
    g_FreefallPushTimer = 1000;
    if (g_FreefallEnemyBody.dead == 1) {
        if (g_FreefallEndingApproach == 0 &&
            data->props.clipRequest != FREEFALL_PLAYER_CLIP_DOWN) {
            if (g_FreefallEnemiesLeft == 0) {
                if (data->props.clipRequest !=
                    FREEFALL_PLAYER_CLIP_DOWN_START) {
                    ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_DOWN_START);
                } else if (data->animFlags & ANIM_ENDED) {
                    ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_DOWN);
                }
            } else if (data->props.clipRequest != FREEFALL_PLAYER_CLIP_IDLE) {
                ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_IDLE);
            }
        } else if (g_FreefallEndingApproach == 2 &&
                   data->props.clipRequest < FREEFALL_PLAYER_CLIP_ENDING_1) {
            ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_ENDING_1);
        } else if (data->props.clipRequest == FREEFALL_PLAYER_CLIP_ENDING_1 &&
                   (data->animFlags & ANIM_ENDED)) {
            ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_ENDING_2);
            RIDE_SMALL_MOTOR(64, 1);
            RIDE_BIG_MOTOR(64, 1);
        } else if (data->props.clipRequest == FREEFALL_PLAYER_CLIP_ENDING_2 &&
                   (data->animFlags & ANIM_ENDED)) {
            ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_ENDING_3);
            if (g_ScriptGlobals.vars.levelEnd == 0) {
                if (g_FreefallPlayerBody.dead == 1) {
                    if (g_RideRestartTimer == 0) {
                        RIDE_RESTART_OR_FAIL();
                    }
                } else {
                    RideLevelWin();
                }
            }
        }
        if (g_FreefallEndingCountdown == 1) {
            g_FreefallPlayerBody.x += (-210 - g_FreefallPlayerBody.x) >> 5;
            g_FreefallPlayerBody.y += (370 - g_FreefallPlayerBody.y) >> 5;
        }
    } else {
        if (data->props.clipRequest != FREEFALL_PLAYER_CLIP_DEATH &&
            data->props.clipRequest != FREEFALL_PLAYER_CLIP_DEAD) {
            ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_DEATH);
        }
        g_FreefallPlayerBody.x += -g_FreefallPlayerBody.x >> 5;
        g_FreefallPlayerBody.y += -g_FreefallPlayerBody.y >> 5;
        g_FreefallPlayerBody.z += 75;
        if (g_FreefallPlayerBody.z > 10000) {
            g_FreefallEnding = 1;
            g_FreefallPlayerBody.z = 10000;
            EntityPartsHideAll(ent);
        }
    }
}

// The shake also keeps him from being hit again.
static inline void FreefallPlayerHitEffects(Entity* ent) {
    s32 index =
        g_FreefallPlayerBody.hitBy->unk160[FREEFALL_OBSTACLE_VAR_SEGMENT];

    g_FreefallShakeTimer = 10;
    FreefallHitBurstSpawn(
        ent, g_FreefallSegments[index]->hitR, g_FreefallSegments[index]->hitG,
        g_FreefallSegments[index]->hitB);
    g_FreefallPlayerBody.hitBy->unk160[FREEFALL_OBSTACLE_VAR_HIT_R] =
        g_FreefallSegments[index]->hitR;
    g_FreefallPlayerBody.hitBy->unk160[FREEFALL_OBSTACLE_VAR_HIT_G] =
        g_FreefallSegments[index]->hitG;
    g_FreefallPlayerBody.hitBy->unk160[FREEFALL_OBSTACLE_VAR_HIT_B] =
        g_FreefallSegments[index]->hitB;
}

static inline void FreefallShakeUpdate(void) {
    if (g_FreefallShakeTimer != 0) {
        g_FreefallShakeX = RngRange(-15, 15);
        g_FreefallShakeY = RngRange(-15, 15);
        g_FreefallShakeTimer--;
    } else {
        g_FreefallShakeX = 0;
        g_FreefallShakeY = 0;
    }
}

static inline void FreefallPlayerSteer(void) {
    if (g_Pads[0].defaultButtons & BUTTON_LEFT) {
        if (g_FreefallPlayerBody.velX >= -127) {
            g_FreefallPlayerBody.velX -= 8;
        }
    } else if (g_Pads[0].defaultButtons & BUTTON_RIGHT) {
        if (g_FreefallPlayerBody.velX < 128) {
            g_FreefallPlayerBody.velX += 8;
        }
    } else if (g_FreefallPlayerBody.velX > 8) {
        g_FreefallPlayerBody.velX -= 8;
    } else if (g_FreefallPlayerBody.velX < -8) {
        g_FreefallPlayerBody.velX += 8;
    } else {
        g_FreefallPlayerBody.velX = 0;
    }
    if (g_Pads[0].defaultButtons & BUTTON_UP) {
        if (g_FreefallPlayerBody.velY >= -127) {
            g_FreefallPlayerBody.velY -= 16;
        }
    } else if (g_Pads[0].defaultButtons & BUTTON_DOWN) {
        if (g_FreefallPlayerBody.velY < 128) {
            g_FreefallPlayerBody.velY += 16;
        }
    } else if (g_FreefallPlayerBody.velY > 8) {
        g_FreefallPlayerBody.velY -= 8;
    } else if (g_FreefallPlayerBody.velY < -8) {
        g_FreefallPlayerBody.velY += 8;
    } else {
        g_FreefallPlayerBody.velY = 0;
    }
}

static inline void FreefallPlayerSlowDown(void) {
    if (g_FreefallPlayerBody.velX > 0) {
        g_FreefallPlayerBody.velX--;
    } else if (g_FreefallPlayerBody.velX < 0) {
        g_FreefallPlayerBody.velX++;
    }
    if (g_FreefallPlayerBody.velY > 0) {
        g_FreefallPlayerBody.velY--;
    } else if (g_FreefallPlayerBody.velY < 0) {
        g_FreefallPlayerBody.velY++;
    }
}

// Main script of the player: restart, who holds whom, health, motors, pad, wall
// and obstacle hits, and the two endings (he dies, or the last enemy does).
// `dir` picks the clip: 1 left, 2 right, 3 down, 4 up, 5 grab.
void FreefallPlayerUpdate(ScriptCtx* ctx) {
    Entity* ent;
    EntityData* data;
    s32 dir;

    ent = ctx->entity;
    data = ent->data;
    if (g_RideRestartTimer > 0 &&
        g_ScriptGlobals.vars.irisRequest == IRIS_NONE) {
        g_RideRestartTimer++;
        if (g_RideRestartTimer >= 21) {
            if (g_RideHelpActor != NULL) {
                // `data` is reused and reloaded, as in RidePlayerUpdate.
                data = g_RideHelpActor->data;
                data->flags.half[0] |= ENTITY_REMOVE;
                data = ent->data;
            }
            SfxVoicesStop();
            FreefallReset();
            g_ScriptGlobals.vars.irisRequest = IRIS_OPEN;
            g_RideRestartTimer = 0;
        }
    }
    g_RideFrameCount++;
    g_FreefallFrameCount++;
    HudCounterUpdate(
        g_RideLivesDigits,
        g_ScriptGlobals.vars.lives - (g_ScriptGlobals.vars.lives != 0), 5);
    HudGaugeUpdate(&g_RidePlayerGauge, data->props.hitPoints);

    FreefallTrackStateUpdate(data);

    if (!g_FreefallPlayerBody.entering) {
        switch (g_FreefallHold) {
        case FREEFALL_HOLD_GRAB:
            break;

        case FREEFALL_HOLD_PLAYER_PUSH:
            FreefallPlayerPushUpdate(data);
            break;

        case FREEFALL_HOLD_ENEMY_PUSH:
            FreefallEnemyPushUpdate();
            break;

        default:
            FreefallPlayerLungeUpdate(data);
            break;
        }
    }

    if (data->props.hitPoints >= 1000) {
        data->props.hitPoints = 999;
    }

    FreefallHeldBodyMove();

    FreefallPlayerHealthUpdate(data);

    if (g_FreefallEnemyHealthRiseTimer > 0) {
        g_FreefallEnemyHealthRiseTimer--;
    }
    if (g_FreefallContactRumble != 0) {
        RIDE_BIG_MOTOR(g_FreefallContactRumble, 2);
    }
    FreefallMotorsUpdate();
    g_ScriptGlobals.vars.bgLayers[0].originX =
        (-g_FreefallPlayerBody.x >> 5) - 30;
    g_ScriptGlobals.vars.bgLayers[0].originY =
        (-g_FreefallPlayerBody.y >> 5) - 20;

    FreefallAmbientVoiceUpdate();

    dir = 0;
    if (!g_FreefallPlayerBody.entering && !g_FreefallPlayerBody.dead &&
        g_FreefallEnemiesLeft != 0) {
        if (data->props.clipRequest != FREEFALL_PLAYER_CLIP_GRAB_REACH &&
            data->props.clipRequest != FREEFALL_PLAYER_CLIP_GRAB_HOLD) {
            if (g_Pads[0].defaultButtons & BUTTON_LEFT) {
                dir = 1;
            } else if (g_Pads[0].defaultButtons & BUTTON_RIGHT) {
                dir = 2;
            }
            if (g_Pads[0].defaultButtons & BUTTON_UP) {
                dir = 4;
            } else if (g_Pads[0].defaultButtons & BUTTON_DOWN) {
                dir = 3;
            }
        }
        if ((g_Pads[0].defaultButtons & BUTTON_CROSS) &&
            ((g_FreefallHold == FREEFALL_HOLD_NONE &&
              g_FreefallPlayerBody.turnRateX == 0 &&
              g_FreefallPlayerBody.turnRateZ == 0 &&
              g_FreefallGrabTimer < 100) ||
             (g_FreefallHold == FREEFALL_HOLD_GRAB &&
              g_FreefallGrabTimer < 300))) {
            dir = 5;
            g_FreefallGrabTimer++;
        } else {
            FreefallGrabRelease();
        }
    }
    if (g_FreefallHold == FREEFALL_HOLD_GRAB) {
        dir = 1;
    } else if (g_FreefallHold == FREEFALL_HOLD_ENEMY_PUSH) {
        dir = 0;
        if (data->props.clipRequest != FREEFALL_PLAYER_CLIP_PUSHED) {
            ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_PUSHED);
        }
    }

    FreefallPlayerClipUpdate(data, dir);
    g_RideLastAction = dir;

    if (data->props.clipRequest == FREEFALL_PLAYER_CLIP_ENTER_JUMP &&
        (data->animTime >> 8) == (data->clip->frameCount >> 1)) {
        SfxPlayVoice(SOUND_FREEFALL_WEX_JUMP, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                     SFX_NOT_POSITIONAL);
    }

    if (!g_FreefallPlayerBody.entering && !g_FreefallPlayerBody.dead &&
        !g_FreefallEnemyBody.dead) {
        if (g_FreefallAmbientVolume < 0x3FFF) {
            g_FreefallAmbientVolume += 0x100;
        } else {
            g_FreefallAmbientVolume = 0x3FFF;
        }
        if (g_RideSpeed >= -175) {
            g_RideSpeed -= 4;
        }
        if (data->props.rot[1].angle > 0) {
            data->props.rot[1].angle -= 4;
        }
    } else if (!g_FreefallPlayerBody.dead && !g_FreefallEnemyBody.dead) {
        g_FreefallPlayerBody.velX = 24;
        g_FreefallPlayerBody.velY = -64;
    }

    g_RidePosition[0] =
        -((g_FreefallPlayerBody.x >> 1) + (g_FreefallPlayerBody.x >> 3));
    g_RidePosition[1] =
        -400 - ((g_FreefallPlayerBody.y >> 1) + (g_FreefallPlayerBody.y >> 3));
    if (g_FreefallEndingIndex < 0) {
        g_RidePosition[2] += g_RideSpeed;
    }
    if (g_FreefallTouching == 1) {
        if (g_FreefallContactRumble < 254) {
            g_FreefallContactRumble += 32;
        } else {
            g_FreefallContactRumble = 254;
        }
    } else {
        g_FreefallContactRumble = 0;
    }
    if (g_FreefallTouching == 0 && g_FreefallHold == FREEFALL_HOLD_NONE &&
        g_FreefallEnding == 0) {
        g_RideBobPhase = (g_RideBobPhase + 0x20) & 0xFFF;
    }

    FreefallBodyUpdate(&g_FreefallPlayerBody, g_FreefallShakeTimer == 0);

    if (g_FreefallPlayerBody.collided & FREEFALL_COLLIDED_WALL) {
        FreefallPlayerWallUpdate(ent, data);
    } else if (g_FreefallPlayerBody.collided & FREEFALL_COLLIDED_OBSTACLE) {
        FreefallPlayerObstacleHit(data);
    } else {
        if (data->props.clipRequest == FREEFALL_PLAYER_CLIP_SCRAPE_RIGHT) {
            ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_SCRAPE_RIGHT_END);
        } else if (
            data->props.clipRequest == FREEFALL_PLAYER_CLIP_SCRAPE_LEFT) {
            ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_SCRAPE_LEFT_END);
        }
        g_FreefallPlayerBody.scrapeVoice = 0;
        g_FreefallPlayerBody.scrapeFrames = 0;
    }

    if (g_FreefallPlayerBody.dead == 1 || g_FreefallEnemyBody.dead == 1) {
        FreefallPlayerEndingUpdate(ent, data);
    }

    if (g_FreefallPlayerBody.collided & FREEFALL_COLLIDED_OBSTACLE) {
        FreefallPlayerHitEffects(ent);
    }
    FreefallShakeUpdate();

    FreefallPlayerPoseSet(data);
    g_FreefallPositionDelta[0] =
        FIXED(g_FreefallPrevPosition[0] - g_RidePosition[0]);
    g_FreefallPositionDelta[1] =
        FIXED(g_FreefallPrevPosition[1] - g_RidePosition[1]);
    if (g_FreefallEnding == 0) {
        FreefallBubbleSpawn(g_FreefallPositionDelta);
    }
    g_FreefallPrevPosition[0] = g_RidePosition[0];
    g_FreefallPrevPosition[1] = g_RidePosition[1];
    g_FreefallPrevPosition[2] = g_RidePosition[2];

    if (!g_FreefallPlayerBody.entering && !g_FreefallPlayerBody.dead &&
        g_FreefallEnemiesLeft != 0 &&
        data->props.clipRequest != FREEFALL_PLAYER_CLIP_GRAB_REACH &&
        data->props.clipRequest != FREEFALL_PLAYER_CLIP_ENTER_END) {
        FreefallPlayerSteer();
    } else {
        FreefallPlayerSlowDown();
    }
}

// The player's attack box touches an obstacle, or the enemy: a grab, a push by
// either side when one lunges at the other, or a shove apart.
void FreefallPlayerContact(ScriptCtx* ctx) {
    EntityData* data;
    EntityData* other;
    FreefallBody* left;
    FreefallBody* right;
    s32* rightVel;
    s32* leftVel;
    s32 dist;
    s32 closeY;
    s32 inReachY;
    s32 playerOnRight;
    s32 sound;

    data = ctx->entity->data;
    other = data->contact->data;
    if (g_FreefallPlayerBody.thrownFrames > 0 ||
        g_FreefallEnemyBody.thrownFrames > 0) {
        return;
    }
    if (data->contactBox->type != BOX_ATTACK) {
        return;
    }
    if (other->contactBox->type == BOX_HURT) {
        g_FreefallPlayerBody.hitBoxes |= 1 << (data->contactBox->id - 1);
        g_FreefallPlayerBody.hitBy = other;
        RIDE_BIG_MOTOR(255, 3);
        g_FreefallContactRumble = 255;
        return;
    }
    if (other->contactBox->type != BOX_TOUCH ||
        g_FreefallHold != FREEFALL_HOLD_NONE || g_FreefallPlayerBody.dead ||
        g_FreefallEnemyBody.dead) {
        return;
    }
    if (g_FreefallPlayerBody.tubeRadius > 300 &&
        g_FreefallEnemyBody.tubeRadius > 300 &&
        (g_FreefallFrameCount & 0x1F) == 0) {
        switch (RngNext() & 7) {
        case 0:
            sound = SOUND_FREEFALL_FIGHT_1;
            break;
        case 1:
            sound = SOUND_FREEFALL_FIGHT_2;
            break;
        case 2:
            sound = SOUND_FREEFALL_FIGHT_3;
            break;
        case 3:
            sound = SOUND_FREEFALL_FIGHT_4;
            break;
        case 4:
            sound = SOUND_FREEFALL_FIGHT_5;
            break;
        default:
            sound = SOUND_FREEFALL_FIGHT_6;
            break;
        }
        SfxPlayVoice(
            sound, SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
    }
    if (ABS(g_FreefallEnemyBody.z - g_FreefallPlayerBody.z) < 20) {
        dist = ABS(g_FreefallEnemyBody.x - g_FreefallPlayerBody.x);
        if (g_FreefallEnemyBody.x < g_FreefallPlayerBody.x) {
            if (g_RideConfig == &g_FreefallConfigLevel11 &&
                g_FreefallEnemyBody.lungeSide == FREEFALL_LUNGE_RIGHT) {
                switch (RngNext() & 3) {
                case 0:
                    sound = SOUND_FREEFALL_BOUNCE_1;
                    break;
                case 1:
                    sound = SOUND_FREEFALL_BOUNCE_2;
                    break;
                case 2:
                    sound = SOUND_FREEFALL_BOUNCE_3;
                    break;
                default:
                    sound = SOUND_FREEFALL_BOUNCE_4;
                    break;
                }
                RIDE_BIG_MOTOR(200, 3);
                SfxPlayVoice(
                    sound, SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
                EntityApplyDamage(data, -75);
                g_FreefallPlayerBody.velX = 400;
                g_FreefallPlayerBody.thrownFrames = 100;
                return;
            }
            if (dist > 50 && dist < 160) {
                right = &g_FreefallPlayerBody;
                rightVel = &g_FreefallPlayerBody.velX;
                left = &g_FreefallEnemyBody;
                leftVel = &g_FreefallEnemyBody.velX;
                goto push;
            }
            if (dist < 50) {
                g_FreefallTouching = 1;
                RIDE_BIG_MOTOR(200, 3);
                g_FreefallPlayerBody.velX = 64;
                g_FreefallEnemyBody.velX = -64;
            }
            return;
        }
        if (dist > 50 && dist < 160) {
            left = &g_FreefallPlayerBody;
            leftVel = &g_FreefallPlayerBody.velX;
            right = &g_FreefallEnemyBody;
            rightVel = &g_FreefallEnemyBody.velX;
            goto push;
        }
        if (dist < 50) {
            g_FreefallTouching = 1;
            RIDE_BIG_MOTOR(200, 3);
            g_FreefallEnemyBody.velX = 64;
            g_FreefallPlayerBody.velX = -64;
        }
        return;
    push:
        closeY = ABS(g_FreefallEnemyBody.y - g_FreefallPlayerBody.y) < 75;
        inReachY = ABS(g_FreefallEnemyBody.y - g_FreefallPlayerBody.y) < 160;
        if (inReachY != 1) {
            return;
        }
        playerOnRight = g_FreefallPlayerBody.x > g_FreefallEnemyBody.x;
        if (closeY == 1 && g_FreefallPushTimer < 200 &&
            ((playerOnRight == 1 &&
              g_FreefallPlayerBody.lungeSide == FREEFALL_LUNGE_LEFT) ||
             (playerOnRight == 0 &&
              g_FreefallPlayerBody.lungeSide == FREEFALL_LUNGE_RIGHT))) {
            g_FreefallPlayerBody.velX = 0;
            g_FreefallPlayerBody.velY = 0;
            g_FreefallEnemyBody.velX = 0;
            g_FreefallEnemyBody.velY = 0;
            g_FreefallHold = FREEFALL_HOLD_PLAYER_PUSH;
            g_FreefallTouching = 1;
            g_FreefallPushTimer = 0;
            g_FreefallHoldOffset[0] =
                g_FreefallEnemyBody.x - g_FreefallPlayerBody.x;
            g_FreefallHoldOffset[1] =
                g_FreefallEnemyBody.y - g_FreefallPlayerBody.y;
            g_FreefallHoldOffset[2] =
                g_FreefallEnemyBody.z - g_FreefallPlayerBody.z;
            SfxPlayVoice(SOUND_FREEFALL_WEX_COME_HERE, SFX_VOLUME_FULL,
                         SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
            return;
        }
        if (closeY == 1 &&
            ((playerOnRight == 1 &&
              g_FreefallEnemyBody.lungeSide == FREEFALL_LUNGE_RIGHT) ||
             (playerOnRight == 0 &&
              g_FreefallEnemyBody.lungeSide == FREEFALL_LUNGE_LEFT))) {
            g_FreefallPlayerBody.velX = 0;
            g_FreefallPlayerBody.velY = 0;
            g_FreefallEnemyBody.velX = 0;
            g_FreefallEnemyBody.velY = 0;
            g_FreefallHold = FREEFALL_HOLD_ENEMY_PUSH;
            g_FreefallTouching = 1;
            g_FreefallPushTimer = 0;
            g_FreefallHoldOffset[0] =
                g_FreefallPlayerBody.x - g_FreefallEnemyBody.x;
            g_FreefallHoldOffset[1] =
                g_FreefallPlayerBody.y - g_FreefallEnemyBody.y;
            g_FreefallHoldOffset[2] =
                g_FreefallPlayerBody.z - g_FreefallEnemyBody.z;
            RIDE_SMALL_MOTOR(160, 5);
            RIDE_BIG_MOTOR(160, 5);
            SfxPlayVoice(SOUND_FREEFALL_WEX_OH_NO, SFX_VOLUME_FULL,
                         SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
            return;
        }
        if (right->x - left->x < 128) {
            g_FreefallTouching = 1;
            RIDE_BIG_MOTOR(200, 3);
            *rightVel = 64;
            *leftVel = -64;
        }
        return;
    }
    if (g_FreefallEnemyBody.recoilFrames == 0 &&
        g_FreefallPlayerBody.recoilFrames == 0) {
        if (data->props.clipRequest == FREEFALL_PLAYER_CLIP_GRAB_REACH &&
            ABS(g_FreefallPlayerBody.x - g_FreefallEnemyBody.x) < 100 &&
            ABS(g_FreefallPlayerBody.y - g_FreefallEnemyBody.y) < 100) {
            SfxPlayVoice(SOUND_RIDE_GRUNT_TORTURE, SFX_VOLUME_FULL,
                         SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
            ENTITY_SET_CLIP(data, FREEFALL_PLAYER_CLIP_GRAB_HOLD);
            g_FreefallHold = FREEFALL_HOLD_GRAB;
            g_FreefallHoldOffset[0] = 0;
            g_FreefallHoldOffset[1] = 0;
            g_FreefallHoldOffset[2] = 0;
            g_RideBobPhase = 0;
            return;
        }
        if (g_FreefallPlayerBody.x > g_FreefallEnemyBody.x) {
            g_FreefallPlayerBody.x += 5;
        } else {
            g_FreefallPlayerBody.x -= 5;
        }
        return;
    }
    g_FreefallTouching = 1;
    if (g_FreefallEnemyBody.x > g_FreefallPlayerBody.x) {
        g_FreefallEnemyBody.x += 5;
    } else {
        g_FreefallEnemyBody.x -= 5;
    }
}

// The script block holds offsets from its start: g_FreefallScriptBase keeps
// that start as an address, g_FreefallSegmentLists the offset table at slot 4's
// offset.
void FreefallTrackSetLists(ScriptCtx* ctx) {
    s32 base;
    s32* table;

    if (g_FreefallScriptBase == 0) {
        base = (s32)ctx->base;
        table = (s32*)(ctx->regs[4] + base);
        g_FreefallScriptBase = base;
        g_FreefallSegmentLists = table;
        g_FreefallSegmentList = (s32*)(table[g_FreefallListIndex++] + base);
    }
}

// Main script of a tube segment (TUBEA). The one that falls behind
// takes the next record, with its obstacle and maybe a pickup. The segment at
// each body's depth gives it the tube's radius.
void FreefallSegmentUpdate(ScriptCtx* ctx) {
    Entity* ent;
    EntityData* data;
    Entity* pickup;
    EntityData* pickupData;
    Particle* node;
    FreefallSegment* segment;
    s32 index;
    s32 z;
    s32 delta;
    s32 range;
    s16 radius;
    s32 diagonal;

    ent = ctx->entity;
    data = ent->data;
    index = data->unk160[FREEFALL_SEGMENT_VAR_INDEX];
    z = g_RidePosition[2] + g_FreefallSegmentOffsets[index];
    while (z < -1599) {
        z += g_FreefallSegmentOffsets[FREEFALL_SEGMENT_COUNT];
    }
    if (z < g_FreefallEnemyBody.z + 3360 && g_FreefallPlayerBody.z + 2016 < z) {
        g_FreefallSegmentAhead = index;
    }
    if (g_FreefallTrackFilling == 1 ||
        (g_FreefallRecycleIndex == index &&
         g_FreefallSegmentOffsets[FREEFALL_SEGMENT_COUNT - 1] - 1600 < z)) {
        g_FreefallSegments[index] = FreefallNextSegment();
        if (g_FreefallEnding == 1 && g_FreefallEndingCountdown == 1 &&
            g_FreefallEndingIndex == -1) {
            g_FreefallEndingIndex = index;
        }
        pickup = g_FreefallPickups[index];
        if (pickup != NULL) {
            pickupData = pickup->data;
            pickupData->flags.half[0] |= ENTITY_REMOVE;
            g_FreefallPickups[index] = NULL;
        }
        if (g_FreefallSegments[index]->obstacleType >= 0) {
            FreefallObstacleCreate(index);
        }
        data->props.rot[2].angle = g_FreefallSegments[index]->angle;
        if (g_FreefallTrackFilling == 0) {
            if (++g_FreefallRecycleIndex == FREEFALL_SEGMENT_COUNT) {
                g_FreefallRecycleIndex = 0;
                g_RidePosition[2] +=
                    g_FreefallSegmentOffsets[FREEFALL_SEGMENT_COUNT];
            }
        }
        if (g_FreefallTrackFilling == 1) {
            data->props.rot[2].angle +=
                ((g_FreefallSegmentOffsets[FREEFALL_SEGMENT_COUNT - 1] -
                  g_FreefallSegmentOffsets[index]) /
                 48) *
                g_FreefallSegments[index]->spin;
            if (index == FREEFALL_SEGMENT_COUNT - 1) {
                g_FreefallTrackFilling = 0;
                g_FreefallRecycleIndex = 0;
            }
        } else {
            g_FreefallPickupTimer--;
            if (g_FreefallTrackState == 1 && g_FreefallPickupTimer == 0) {
                segment = g_FreefallSegments[index];
                if (segment->obstacleType < 0 && segment->radius > 300) {
                    pickup = ActorCreate(
                        ACTOR_CLASS_EXTRA_LIFE, EXTRA_LIFE_FREEFALL_HEALTH);
                    g_FreefallPickups[index] = pickup;
                    if (pickup == NULL) {
                        //! @bug The return also skips placing and turning the
                        //! segment this frame.
                        g_FreefallPickupTimer = 15;
                        return;
                    }
                    range = g_FreefallSegments[index]->radius - 100;
                    g_FreefallPickupOffsets[index * 4] =
                        RngRange(-range, range);
                    g_FreefallPickupOffsets[index * 4 + 1] =
                        RngRange(-range, range);
                    pickupData = g_FreefallPickups[index]->data;
                    pickupData->props.scale = 48;
                    pickupData->props.axisScale[0] = 48;
                    pickupData->props.axisScale[1] = 48;
                    pickupData->props.axisScale[2] = 48;
                    pickupData->props.axisScaleTarget[0] = 48;
                    pickupData->props.axisScaleTarget[1] = 48;
                    pickupData->props.axisScaleTarget[2] = 48;
                    pickupData->flags.half[0] |= ENTITY_NO_CULL;
                    pickupData->props.flags &= ~PROPS_ON_PATH;
                }
            }
            if (g_FreefallPickupTimer == 0) {
                g_FreefallPickupTimer = (RngNext() & 0x10) + 16;
            }
        }
    }
    if (g_FreefallEndingIndex == index) {
        delta = (1300 - z) >> 4;
        if (delta < g_RideSpeed) {
            g_RidePosition[2] += g_RideSpeed;
        } else {
            g_RidePosition[2] += delta;
            g_FreefallEndingApproach = (z < 1500) ? 2 : 1;
        }
    }
    data->props.rot[2].angle += g_FreefallSegments[index]->spin;
    data->pathState.x =
        FIXED(g_RideViewOrigin[0] + g_RidePosition[0] + g_FreefallShakeX);
    data->pathState.y =
        FIXED(g_RideViewOrigin[1] + g_RidePosition[1] + g_FreefallShakeY);
    data->pathState.z = FIXED(g_RideViewOrigin[2] + z);
    if (data->pathState.z < -FIXED(4096)) {
        g_FreefallAmbientSegment = index;
    }
    pickup = g_FreefallPickups[index];
    if (pickup != NULL) {
        node = pickup->sprite;
        pickupData = pickup->data;
        if (node != NULL && (node->sprite->flags & SPRITE_SCREEN)) {
            pickupData->flags.half[0] |= ENTITY_REMOVE;
            g_FreefallPickups[index] = NULL;
        } else {
            pickupData->pathState.x =
                FIXED(g_RideViewOrigin[0] + g_RidePosition[0] +
                      g_FreefallPickupOffsets[index * 4] + g_FreefallShakeX);
            pickupData->pathState.y = FIXED(
                g_RideViewOrigin[1] + g_RidePosition[1] +
                g_FreefallPickupOffsets[index * 4 + 1] + g_FreefallShakeY);
            pickupData->pathState.z = FIXED(g_RideViewOrigin[2] + z);
        }
    }
    if (z < g_FreefallPlayerBody.z + FREEFALL_SEGMENT_LENGTH / 2 &&
        g_FreefallPlayerBody.z - FREEFALL_SEGMENT_LENGTH / 2 < z) {
        g_FreefallPlayerBody.segment = index;
        radius = g_FreefallSegments[index]->radius;
        if (g_FreefallPlayerBody.tubeRadius != radius) {
            // 181/256 is the cosine of 45 degrees.
            diagonal = (radius * 181) >> 8;
            g_FreefallPlayerBody.tubeRadius = radius;
            g_FreefallPlayerBody.tubeDiagonal = diagonal;
            if (diagonal > 0) {
                g_FreefallPlayerBody.tubeSlopeNear =
                    FIXED(radius - diagonal) / diagonal;
                g_FreefallPlayerBody.tubeSlopeFar =
                    FIXED(diagonal) / (radius - diagonal);
            }
        }
    }
    if (z < g_FreefallEnemyBody.z + FREEFALL_SEGMENT_LENGTH / 2 &&
        g_FreefallEnemyBody.z - FREEFALL_SEGMENT_LENGTH / 2 < z) {
        g_FreefallEnemyBody.segment = index;
        radius = g_FreefallSegments[index]->radius;
        if (g_FreefallEnemyBody.tubeRadius != radius) {
            diagonal = (radius * 181) >> 8;
            g_FreefallEnemyBody.tubeRadius = radius;
            g_FreefallEnemyBody.tubeDiagonal = diagonal;
            if (diagonal > 0) {
                g_FreefallEnemyBody.tubeSlopeNear =
                    FIXED(radius - diagonal) / diagonal;
                g_FreefallEnemyBody.tubeSlopeFar =
                    FIXED(diagonal) / (radius - diagonal);
            }
        }
    }
    if (g_FreefallSegmentParts[index] != g_FreefallSegments[index]->part) {
        EntityPartSwap(ent, g_FreefallSegments[index]->part,
                       g_FreefallSegmentParts[index]);
        g_FreefallSegmentParts[index] = g_FreefallSegments[index]->part;
    }
    if (g_FreefallSegments[index]->part < 0) {
        data->flags.half[0] |= ENTITY_HIDDEN;
    } else {
        data->flags.half[0] &= ~ENTITY_HIDDEN;
    }
}

// Main script of an obstacle, moving with its segment. Type 13
// (PROP_FAN) blows both bodies aside.
void FreefallObstacleUpdate(ScriptCtx* ctx) {
    EntityData* data;
    s32 index;
    s32 z;

    data = ctx->entity->data;
    index = data->unk160[FREEFALL_OBSTACLE_VAR_SEGMENT];
    z = g_RidePosition[2] + g_FreefallSegmentOffsets[index] +
        data->unk160[FREEFALL_OBSTACLE_VAR_OFFSET_Z];
    while (z < -799) {
        z += g_FreefallSegmentOffsets[FREEFALL_SEGMENT_COUNT];
    }
    if (z < g_FreefallPlayerBody.z + FREEFALL_SEGMENT_LENGTH / 2 &&
        z > g_FreefallPlayerBody.z - FREEFALL_SEGMENT_LENGTH &&
        g_FreefallSegments[index]->obstacleType == 13) {
        g_FreefallPlayerBody.velX -=
            g_SinCosTable[(data->props.rot[2].angle + 0xF00) & 0xFFF] >> 23;
        g_FreefallPlayerBody.velY -=
            g_SinCosTable[(data->props.rot[2].angle + 0xB00) & 0xFFF] >> 23;
    }
    //! @bug Sixteen times the player's 672 (0x2A00 for 0x2A0): the last test is
    //! the one that bounds the reach, at two segments.
    if (z < g_FreefallEnemyBody.z + 10752 &&
        z > g_FreefallEnemyBody.z - FREEFALL_SEGMENT_LENGTH &&
        g_FreefallSegments[index]->obstacleType == 13 &&
        z < g_FreefallEnemyBody.z + FREEFALL_SEGMENT_LENGTH * 2) {
        g_FreefallEnemyBody.velX -=
            g_SinCosTable[(data->props.rot[2].angle + 0xF00) & 0xFFF] >> 24;
        g_FreefallEnemyBody.velY -=
            g_SinCosTable[(data->props.rot[2].angle + 0xB00) & 0xFFF] >> 24;
    }
    if (g_FreefallRecycleIndex == index &&
        z > g_FreefallSegmentOffsets[FREEFALL_SEGMENT_COUNT - 1] - 800) {
        data->flags.half[0] |= ENTITY_REMOVE;
    } else {
        data->props.rot[2].angle += g_FreefallSegments[index]->obstacleSpin;
        data->pathState.x =
            FIXED(g_RideViewOrigin[0] + g_RidePosition[0] + g_FreefallShakeX);
        data->pathState.y =
            FIXED(g_RideViewOrigin[1] + g_RidePosition[1] + g_FreefallShakeY);
        data->pathState.z = FIXED(g_RideViewOrigin[2] + z);
    }
    if (data->unk160[FREEFALL_OBSTACLE_VAR_PASSED] == 0 &&
        data->pathState.z < -FIXED(4096)) {
        data->unk160[FREEFALL_OBSTACLE_VAR_PASSED] = 1;
        if (g_FreefallPlayerBody.dead != 1 ||
            (g_FreefallSegments[index]->passSound !=
                 SOUND_FREEFALL_WEX_DISCO_1 &&
             g_FreefallSegments[index]->passSound !=
                 SOUND_FREEFALL_WEX_DISCO_2)) {
            SfxPlayVoice(g_FreefallSegments[index]->passSound, SFX_VOLUME_FULL,
                         SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
        }
    }
}

// Of the enemy's actor, leaves only the part of the ending.
static inline void FreefallEnemyShowEndPart(Entity* ent) {
    EntityPartsHideAll(ent);
    if (g_RideConfig == &g_FreefallConfigLevel5) {
        EntityPartSwap(
            g_FreefallEnemy, FREEFALL_ENEMY_PART_LEVEL5_PARACHUTE, -1);
    } else {
        EntityPartSwap(
            g_FreefallEnemy, FREEFALL_ENEMY_PART_LEVEL11_PARACHUTE, -1);
    }
}

static inline void FreefallEnemyLungeVoiceUpdate(void) {
    if (g_RideConfig == &g_FreefallConfigLevel11 &&
        g_FreefallEnemyBody.lungeSide == FREEFALL_LUNGE_RIGHT) {
        if (g_FreefallEnemyLungeVoice == 0) {
            g_FreefallEnemyLungeVoice =
                SfxPlayVoice(SOUND_FREEFALL_PROPELLER_LOOP, SFX_VOLUME_FULL,
                             SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
        } else {
            SfxVoiceUpdate(
                g_FreefallEnemyLungeVoice, SOUND_FREEFALL_PROPELLER_LOOP,
                SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_PITCH_NORMAL);
        }
    } else {
        g_FreefallEnemyLungeVoice = 0;
    }
}

static inline void FreefallEnemyLungeEnd(EntityData* data) {
    if (g_FreefallEnemyBody.lungeSide == FREEFALL_LUNGE_LEFT) {
        ENTITY_SET_CLIP(data, FREEFALL_ENEMY_CLIP_LUNGE_LEFT_END);
        g_FreefallEnemyBody.lungeSide = FREEFALL_LUNGE_NONE;
    } else if (g_FreefallEnemyBody.lungeSide == FREEFALL_LUNGE_RIGHT) {
        ENTITY_SET_CLIP(data, FREEFALL_ENEMY_CLIP_LUNGE_RIGHT_END);
        g_FreefallEnemyBody.lungeSide = FREEFALL_LUNGE_NONE;
    }
}

// The player is dead: the enemy flies to the ending's place, then the level
// restarts or ends.
static inline void FreefallEnemyWinUpdate(EntityData* data) {
    if (g_FreefallEndingCountdown == 1) {
        if (data->props.clipRequest != FREEFALL_ENEMY_CLIP_PARACHUTE_START &&
            data->props.clipRequest != FREEFALL_ENEMY_CLIP_PARACHUTE) {
            ENTITY_SET_CLIP(data, FREEFALL_ENEMY_CLIP_PARACHUTE_START);
            SfxPlayVoice(SOUND_FREEFALL_PARACHUTE, SFX_VOLUME_FULL,
                         SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
        }
        g_FreefallEnemyBody.x += (-190 - g_FreefallEnemyBody.x) >> 5;
        g_FreefallEnemyBody.y += (370 - g_FreefallEnemyBody.y) >> 5;
        if (g_FreefallEndingApproach == 2 &&
            g_ScriptGlobals.vars.levelEnd == 0 && g_RideRestartTimer == 0) {
            RIDE_RESTART_OR_FAIL();
        }
    }
}

static inline s32 FreefallEnemyGoneSound(s32 index) {
    switch (index) {
    case 0:
        return SOUND_FREEFALL_WEX_MAMA_1;

    case 1:
        return SOUND_FREEFALL_WEX_MAMA_2;

    case 2:
        return SOUND_FREEFALL_WEX_MAMA_3;

    case 3:
        return SOUND_RIDE_WEX_YEAH;

    default:
        return SOUND_RIDE_WEX_LATER;
    }
}

static inline void FreefallNextEnemyEnter(Entity* ent, EntityData* data) {
    EntityPartsHideAll(ent);
    data->props.rot[0].angle = 0x300;
    data->props.facing = 0;
    data->props.hitPoints = 999;
    data->props.flags |= PROPS_COLLIDABLE;
    g_FreefallEnemyDodging = 0;
    g_FreefallEnemyAttackTimer = FREEFALL_ENEMY_ATTACK_DELAY;
    g_FreefallSegmentAhead = -1;
    FreefallBodyReset(&g_FreefallEnemyBody);
    g_FreefallEnemyBody.isEnemy = 1;
    g_FreefallEnemyBody.z = -1500;
}

static inline void FreefallLastEnemyGone(Entity* ent, EntityData* data) {
    if (g_FreefallEnding == 0) {
        data->props.flags &= ~PROPS_COLLIDABLE;
        FreefallEnemyShowEndPart(ent);
        ENTITY_SET_CLIP(data, FREEFALL_ENEMY_CLIP_PARACHUTE_START);
        SfxPlayVoice(SOUND_FREEFALL_PARACHUTE, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                     SFX_NOT_POSITIONAL);
    }
    g_FreefallEnding = 1;
    g_FreefallEnemyBody.z = 10000;
}

static inline void FreefallEnemyHeldClipUpdate(EntityData* data) {
    if (g_FreefallHold == FREEFALL_HOLD_GRAB ||
        g_FreefallHold == FREEFALL_HOLD_PLAYER_PUSH) {
        if (data->props.clipRequest != FREEFALL_ENEMY_CLIP_HELD) {
            ENTITY_SET_CLIP(data, FREEFALL_ENEMY_CLIP_HELD);
        }
    } else if (data->props.clipRequest == FREEFALL_ENEMY_CLIP_HELD) {
        ENTITY_SET_CLIP(data, FREEFALL_ENEMY_CLIP_IDLE);
    }
}

static inline void FreefallEnemyThrownHit(Entity* ent, EntityData* data) {
    s32 sound;

    EntityApplyDamage(data, -150);
    FreefallSparksSpawn(ent, &g_FreefallEnemyBody);
    switch (RngNext() & 3) {
    case 1:
        sound = SOUND_FREEFALL_GRUNT_YELL_2;
        break;

    case 2:
        sound = SOUND_FREEFALL_GRUNT_YELL_3;
        break;

    case 0:
    default:
        sound = SOUND_FREEFALL_GRUNT_YELL_1;
        break;
    }
    SfxPlayVoice(sound, SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
    SfxPlayVoice(SOUND_FREEFALL_BODY_WALL_1, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                 SFX_NOT_POSITIONAL);
    SfxPlayVoice(SOUND_FREEFALL_BODY_WALL_2, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                 SFX_NOT_POSITIONAL);
    SfxPlayVoice(SOUND_FREEFALL_BODY_HIT_1, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                 SFX_NOT_POSITIONAL);
    SfxPlayVoice(SOUND_FREEFALL_BODY_HIT_2, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                 SFX_NOT_POSITIONAL);
    SfxPlayVoice(SOUND_FREEFALL_BEAM_HIT, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                 SFX_NOT_POSITIONAL);
}

static inline void FreefallEnemyScrapeUpdate(Entity* ent, EntityData* data) {
    if (g_FreefallHold == FREEFALL_HOLD_PLAYER_PUSH) {
        EntityApplyDamage(data, -5);
        if (!(g_RideFrameCount & 7)) {
            FreefallSparksSpawn(ent, &g_FreefallEnemyBody);
        }
        RIDE_BIG_MOTOR(200, 3);
    }
    if (g_FreefallEnemyBody.scrapeVoice == 0) {
        g_FreefallEnemyBody.scrapeVoice =
            SfxPlayVoice(SOUND_FREEFALL_ENEMY_SCRAPE_LOOP, SFX_VOLUME_FULL,
                         SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
    } else {
        g_FreefallEnemyBody.scrapeFrames++;
        SfxVoiceUpdate(
            g_FreefallEnemyBody.scrapeVoice, SOUND_FREEFALL_ENEMY_SCRAPE_LOOP,
            0x1FFF, SFX_PAN_CENTER, SFX_PITCH_NORMAL);
    }
    if ((RngNext() & 0xFF) > 240) {
        SfxPlayVoice(SOUND_FREEFALL_SPARKS, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                     SFX_NOT_POSITIONAL);
    }
}

static inline void FreefallEnemyObstacleHit(
    Entity* ent, EntityData* data, s32 index) {
    FreefallHitBurstSpawn(
        ent, g_FreefallSegments[index]->hitR, g_FreefallSegments[index]->hitG,
        g_FreefallSegments[index]->hitB);
    if (!g_FreefallPlayerBody.dead && !g_FreefallEnemyBody.dead) {
        EntityApplyDamage(data, -150);
    }
    if (g_FreefallHold != FREEFALL_HOLD_NONE) {
        if (g_FreefallHold == FREEFALL_HOLD_GRAB) {
            g_FreefallPlayerBody.hitBoxes = 0;
            g_FreefallGrabTimer = 1000;
            FreefallBodySpinStop(&g_FreefallPlayerBody);
        }
        g_FreefallEnemyBody.recoilFrames = 20;
        g_FreefallHold = FREEFALL_HOLD_NONE;
        g_FreefallPushTimer = 1000;
    }
}

static inline void FreefallEnemyLungeLeft(EntityData* data) {
    if (g_FreefallEnemyBody.lungeSide != FREEFALL_LUNGE_LEFT) {
        if (g_FreefallEnemyBody.lungeSide == FREEFALL_LUNGE_RIGHT) {
            g_FreefallEnemyAttackTimer = FREEFALL_ENEMY_ATTACK_DELAY;
        } else {
            ENTITY_SET_CLIP(data, FREEFALL_ENEMY_CLIP_LUNGE_LEFT_START);
            g_FreefallEnemyBody.lungeSide = FREEFALL_LUNGE_LEFT;
        }
    }
}

static inline void FreefallEnemyLungeRight(EntityData* data) {
    if (g_FreefallEnemyBody.lungeSide != FREEFALL_LUNGE_RIGHT) {
        if (g_FreefallEnemyBody.lungeSide == FREEFALL_LUNGE_LEFT) {
            g_FreefallEnemyAttackTimer = FREEFALL_ENEMY_ATTACK_DELAY;
        } else {
            ENTITY_SET_CLIP(data, FREEFALL_ENEMY_CLIP_LUNGE_RIGHT_START);
            g_FreefallEnemyBody.lungeSide = FREEFALL_LUNGE_RIGHT;
        }
    }
}

static inline void FreefallEnemyWanderUpdate(void) {
    if (!(g_RideFrameCount & 0xFF)) {
        g_FreefallEnemyWanderTarget[0] =
            RngRange(-g_FreefallEnemyBody.tubeRadius,
                     g_FreefallEnemyBody.tubeRadius) >>
            1;
        g_FreefallEnemyWanderTarget[1] =
            RngRange(-g_FreefallEnemyBody.tubeRadius,
                     g_FreefallEnemyBody.tubeRadius) >>
            1;
    }
}

static inline void FreefallEnemySlowDown(void) {
    if (g_FreefallEnemyBody.velX > 4) {
        g_FreefallEnemyBody.velX -= 4;
    } else if (g_FreefallEnemyBody.velX < -4) {
        g_FreefallEnemyBody.velX += 4;
    } else {
        g_FreefallEnemyBody.velX = 0;
    }
    if (g_FreefallEnemyBody.velY > 4) {
        g_FreefallEnemyBody.velY -= 4;
    } else if (g_FreefallEnemyBody.velY < -4) {
        g_FreefallEnemyBody.velY += 4;
    } else {
        g_FreefallEnemyBody.velY = 0;
    }
}

static inline void FreefallEnemyPoseSet(EntityData* data) {
    data->pathState.x =
        FIXED(g_RideViewOrigin[0] + g_RidePosition[0] + g_FreefallEnemyBody.x) -
        (g_SinCosTable[g_RideBobPhase] >> 11);
    data->pathState.y =
        FIXED(g_RideViewOrigin[1] + g_RidePosition[1] + g_FreefallEnemyBody.y) -
        (g_SinCosTable[(g_RideBobPhase * 2) & 0xFFE] >> 12);
    data->pathState.z = FIXED(g_RideViewOrigin[2] + g_FreefallEnemyBody.z);
    data->props.rot[0].angle = g_FreefallEnemyBody.angleX + 0x400;
    data->props.rot[2].angle = g_FreefallEnemyBody.angleZ;
}

// Main script of the enemy: its death and the next one's entry, wall and
// obstacle hits, and where it heads: a pickup, the player once
// g_FreefallEnemyAttackTimer runs out, away from him until then, or a random
// target while they are at different depths. `dir` picks the clip: 1 and 2 the
// player is far to the left or right, 3 and 4 it moves left or right.
void FreefallEnemyUpdate(ScriptCtx* ctx) {
    Entity* ent;
    EntityData* data;
    s32 dir;
    s32 moved;
    // One local for three values: dying in 4 places, it gets the ROM's $a0.
    s32 value;
    s32 targetX;
    s32 targetY;

    ent = ctx->entity;
    data = ent->data;
    HudCounterUpdate(g_FreefallEnemyDigits, g_FreefallEnemiesLeft - 1, 5);
    HudGaugeUpdate(&g_RideEnemyGauge, data->props.hitPoints);
    if (data->props.hitPoints >= 1000) {
        data->props.hitPoints = 999;
    }

    if (!g_FreefallEnemyBody.dead) {
        FreefallEnemyLungeVoiceUpdate();
        if (!g_FreefallEnemyBody.entering && data->props.hitPoints <= 0) {
            if (!g_FreefallEnemyBody.dead) {
                SfxPlayVoice(SOUND_FREEFALL_ENEMY_FALL, SFX_VOLUME_FULL,
                             SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
            }
            g_FreefallEnemyBody.dead = 1;
            g_FreefallHold = FREEFALL_HOLD_NONE;
            g_FreefallContactRumble = 0;
            data->props.flags &= ~PROPS_COLLIDABLE;
            g_FreefallPlayerBody.recoilFrames = 0;
        } else {
            value = ((s16)(data->props.hitPoints / 10) -
                     g_FreefallEnemyEasedHealth) >>
                    3;
            g_FreefallEnemyEasedHealth += value;
            if (value > 0) {
                g_FreefallEnemyHealthRiseTimer = 60;
            }
        }
    }
    moved = 0;
    dir = 0;
    if (g_FreefallEnemyBody.z > 0) {
        g_FreefallEnemyBody.entering = 0;
    }

    if (!g_FreefallEnemyBody.entering && g_FreefallHold == FREEFALL_HOLD_NONE &&
        g_FreefallEnemyAttackTimer > 0) {
        FreefallEnemyLungeEnd(data);
    }

    if (g_FreefallEnemyBody.dead == 1 || g_FreefallPlayerBody.dead == 1) {
        g_FreefallEnemyBody.velX = 0;
        g_FreefallEnemyBody.velY = 0;
        if (g_FreefallPlayerBody.dead == 1) {
            FreefallEnemyWinUpdate(data);
        } else {
            g_FreefallEnemyBody.x += -g_FreefallEnemyBody.x >> 5;
            g_FreefallEnemyBody.y += -g_FreefallEnemyBody.y >> 5;
            g_FreefallEnemyBody.z += 150;
            if (g_FreefallEnemyBody.z > 10000) {
                if (g_FreefallEnemiesLeft > 0) {
                    value = (g_RideConfig == &g_FreefallConfigLevel11 ? 5 : 3) -
                            g_FreefallEnemiesLeft;
                    SfxPlayVoice(FreefallEnemyGoneSound(value), SFX_VOLUME_FULL,
                                 SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
                    g_FreefallEnemiesLeft--;
                }
                if (g_FreefallEnemiesLeft != 0) {
                    FreefallNextEnemyEnter(ent, data);
                } else {
                    FreefallLastEnemyGone(ent, data);
                }
            }
        }
    }

    FreefallEnemyHeldClipUpdate(data);

    FreefallBodyUpdate(&g_FreefallEnemyBody, 1);

    if (!g_FreefallEnemyBody.entering && !g_FreefallEnemyBody.dead) {
        if (g_FreefallEnemyBody.collided & FREEFALL_COLLIDED_WALL) {
            if ((g_FreefallPlayerBody.scrapeVoice == 0 ||
                 g_FreefallTouching == 0) &&
                !g_FreefallPlayerBody.dead &&
                g_FreefallEnemyBody.tubeRadius > 300) {
                if (g_FreefallEnemyBody.thrownFrames > 0 ||
                    g_FreefallEnemyBody.scrapeFrames >= 25) {
                    if (g_FreefallEnemyBody.thrownFrames > 0) {
                        FreefallEnemyThrownHit(ent, data);
                    }
                    if (g_FreefallHold == FREEFALL_HOLD_PLAYER_PUSH) {
                        g_FreefallHold = FREEFALL_HOLD_NONE;
                        g_FreefallPushTimer = 1000;
                    }
                    g_FreefallEnemyBody.thrownFrames = 0;
                    g_FreefallEnemyBody.scrapeFrames = 0;
                    g_FreefallEnemyBody.recoilFrames = 20;
                    g_FreefallEnemyAttackTimer = FREEFALL_ENEMY_ATTACK_DELAY;
                    FreefallBodySpinOffWall(&g_FreefallEnemyBody);
                } else {
                    FreefallEnemyScrapeUpdate(ent, data);
                    if (g_FreefallTouching == 1 &&
                        data->props.clipRequest <
                            FREEFALL_ENEMY_CLIP_SCRAPE_RIGHT) {
                        dir = 1;
                        if (g_FreefallEnemyBody.x > 0) {
                            ENTITY_SET_CLIP(
                                data, FREEFALL_ENEMY_CLIP_SCRAPE_RIGHT_START);
                        } else {
                            ENTITY_SET_CLIP(
                                data, FREEFALL_ENEMY_CLIP_SCRAPE_LEFT_START);
                        }
                    }
                    if (g_FreefallTouching == 0 &&
                        g_FreefallHold == FREEFALL_HOLD_NONE &&
                        g_FreefallEnemyBody.tubeRadius > 300) {
                        if (g_FreefallEnemyBody.x > 0) {
                            dir = 3;
                        } else if (g_FreefallEnemyBody.x < 0) {
                            dir = 4;
                        }
                        g_FreefallEnemyBody.velX = -g_FreefallEnemyBody.x >> 3;
                        g_FreefallEnemyBody.velY = -g_FreefallEnemyBody.y >> 3;
                    }
                }
            }
        } else if (g_FreefallEnemyBody.collided & FREEFALL_COLLIDED_OBSTACLE) {
            value = g_FreefallEnemyBody.hitBy
                        ->unk160[FREEFALL_OBSTACLE_VAR_SEGMENT];
            FreefallEnemyObstacleHit(ent, data, value);
        } else {
            if (data->props.clipRequest == FREEFALL_ENEMY_CLIP_SCRAPE_RIGHT) {
                ENTITY_SET_CLIP(data, FREEFALL_ENEMY_CLIP_SCRAPE_RIGHT_END);
            } else if (
                data->props.clipRequest == FREEFALL_ENEMY_CLIP_SCRAPE_LEFT) {
                ENTITY_SET_CLIP(data, FREEFALL_ENEMY_CLIP_SCRAPE_LEFT_END);
            }
            targetX = -99999;
            targetY = 0;
            g_FreefallEnemyBody.scrapeVoice = 0;
            g_FreefallEnemyBody.scrapeFrames = 0;
            if (g_FreefallHold != FREEFALL_HOLD_PLAYER_PUSH &&
                g_FreefallEnemyBody.thrownFrames == 0 &&
                !g_FreefallEnemyDodging && g_FreefallEnemyBody.turnRateX == 0 &&
                g_FreefallEnemyBody.turnRateZ == 0) {
                if (ABS(g_FreefallEnemyBody.z - g_FreefallPlayerBody.z) < 20) {
                    if (g_FreefallPushTimer != 0 &&
                        g_FreefallHold == FREEFALL_HOLD_NONE &&
                        ABS(g_FreefallEnemyBody.y - g_FreefallPlayerBody.y) <
                            150) {
                        if (g_FreefallEnemyBody.y < g_FreefallPlayerBody.y) {
                            moved = 1;
                            if (g_FreefallEnemyBody.y > 0) {
                                g_FreefallEnemyBody.velY -= 32;
                            }
                        } else {
                            moved = 1;
                            if (g_FreefallEnemyBody.y < 0) {
                                g_FreefallEnemyBody.velY += 32;
                            }
                        }
                    } else if (
                        //! @bug None is -1: a pickup in segment 0 is ignored.
                        g_FreefallSegmentAhead > 0 &&
                        g_FreefallPickups[g_FreefallSegmentAhead] != NULL) {
                        targetX =
                            g_FreefallPickupOffsets[g_FreefallSegmentAhead *
                                                    4] *
                            4;
                        targetY =
                            g_FreefallPickupOffsets[g_FreefallSegmentAhead * 4 +
                                                    1] *
                            4;
                    } else if (g_FreefallEnemyAttackTimer <= 0) {
                        if (g_FreefallHold == FREEFALL_HOLD_ENEMY_PUSH) {
                            targetX = 0;
                            targetY = 0;
                        } else {
                            g_FreefallEnemyAttackTimer--;
                            if (g_FreefallEnemyAttackTimer < -64) {
                                g_FreefallEnemyAttackTimer =
                                    FREEFALL_ENEMY_ATTACK_DELAY;
                            }
                            if (ABS(g_FreefallEnemyBody.y -
                                    g_FreefallPlayerBody.y) < 150) {
                                if (g_FreefallEnemyBody.x >
                                    g_FreefallPlayerBody.x) {
                                    FreefallEnemyLungeLeft(data);
                                    moved = 1;
                                    if (g_FreefallEnemyBody.velX >= -127) {
                                        g_FreefallEnemyBody.velX -= 8;
                                    }
                                } else {
                                    FreefallEnemyLungeRight(data);
                                    if (g_FreefallEnemyBody.velX < 128) {
                                        g_FreefallEnemyBody.velX += 8;
                                    }
                                    moved = 1;
                                }
                            } else if (g_FreefallPlayerBody.y <
                                       g_FreefallEnemyBody.y) {
                                if (g_FreefallEnemyBody.velY >= -127) {
                                    g_FreefallEnemyBody.velY -= 8;
                                }
                                moved = 1;
                            } else {
                                if (g_FreefallEnemyBody.velY < 128) {
                                    g_FreefallEnemyBody.velY += 8;
                                }
                                moved = 1;
                            }
                        }
                    } else {
                        g_FreefallEnemyAttackTimer--;
                        if (g_FreefallPlayerBody.x < g_FreefallEnemyBody.x) {
                            if (g_FreefallPlayerBody.x < 0) {
                                targetX = g_FreefallEnemyBody.tubeRadius >> 1;
                                targetY = 0;
                            } else if (g_FreefallPlayerBody.y > 0) {
                                targetX = 0;
                                targetY = -g_FreefallEnemyBody.tubeRadius >> 1;
                            } else {
                                targetX = 0;
                                targetY = g_FreefallEnemyBody.tubeRadius >> 1;
                            }
                        } else if (g_FreefallPlayerBody.x > 0) {
                            targetX = -g_FreefallEnemyBody.tubeRadius >> 1;
                            targetY = 0;
                        } else if (g_FreefallPlayerBody.y > 0) {
                            targetX = 0;
                            targetY = -g_FreefallEnemyBody.tubeRadius >> 1;
                        } else {
                            targetX = 0;
                            targetY = g_FreefallEnemyBody.tubeRadius >> 1;
                        }
                    }
                } else {
                    FreefallEnemyWanderUpdate();
                    targetX = g_FreefallEnemyWanderTarget[0];
                    targetY = g_FreefallEnemyWanderTarget[1];
                }
                if (targetX != -99999) {
                    if (targetX < g_FreefallEnemyBody.x) {
                        dir = 3;
                    } else if (g_FreefallEnemyBody.x < targetX) {
                        dir = 4;
                    }
                    if (ABS(g_FreefallEnemyBody.x - targetX) > 32) {
                        g_FreefallEnemyBody.velX +=
                            (((targetX - g_FreefallEnemyBody.x) >> 2) -
                             g_FreefallEnemyBody.velX) >>
                            3;
                    } else {
                        g_FreefallEnemyBody.x +=
                            (targetX - g_FreefallEnemyBody.x) >> 3;
                        g_FreefallEnemyBody.velX = 0;
                    }
                    if (ABS(g_FreefallEnemyBody.y - targetY) > 32) {
                        g_FreefallEnemyBody.velY +=
                            (((targetY - g_FreefallEnemyBody.y) >> 2) -
                             g_FreefallEnemyBody.velY) >>
                            3;
                        moved = 1;
                    } else {
                        g_FreefallEnemyBody.y +=
                            (targetY - g_FreefallEnemyBody.y) >> 3;
                        g_FreefallEnemyBody.velY = 0;
                        moved = 1;
                    }
                }
            }
        }
    } else {
        g_FreefallEnemyBody.z += 15;
    }

    if (!moved && !g_FreefallEnemyDodging) {
        FreefallEnemySlowDown();
    }
    if (g_FreefallEnemyBody.velX == 0 && !g_FreefallEnemyDodging) {
        if (g_FreefallPlayerBody.x + 150 < g_FreefallEnemyBody.x) {
            dir = 1;
        } else if (g_FreefallEnemyBody.x < g_FreefallPlayerBody.x - 150) {
            dir = 2;
        }
    }
    if (data->animFlags & ANIM_ENDED) {
        ENTITY_SET_CLIP(
            data, s_FreefallEnemyClips[data->props.clipRequest * 8 + dir]);
    }
    D_8007791C = dir;

    if (g_FreefallEnding == 1 && g_FreefallEnemiesLeft == 0) {
        FreefallPlayerPoseSet(data);
        FreefallEnemyShowEndPart(ent);
    } else {
        FreefallEnemyPoseSet(data);
    }
    g_FreefallEnemyDodging = 0;
    g_FreefallTouching = 0;
    g_FreefallSegmentAhead = -1;
    if (!g_FreefallEnemyBody.dead && g_FreefallEnemyBody.z > -500) {
        EntityPartsShowAll(ent);
        if (g_FreefallEndingCountdown != 1) {
            if (g_RideConfig == &g_FreefallConfigLevel5) {
                EntityPartSwap(
                    g_FreefallEnemy, -1, FREEFALL_ENEMY_PART_LEVEL5_PARACHUTE);
            } else {
                EntityPartSwap(
                    g_FreefallEnemy, -1, FREEFALL_ENEMY_PART_LEVEL11_PARACHUTE);
            }
        }
    }
}

// An obstacle touches the enemy: attack box 4 only makes it dodge, away from
// the obstacle's box; the others are hits.
void FreefallEnemyContact(ScriptCtx* ctx) {
    EntityData* data;
    EntityData* other;
    CollisionBox* box;
    s32 dir;

    data = ctx->entity->data;
    other = data->contact->data;
    if (g_FreefallEnemyBody.entering || g_FreefallEnemyBody.dead) {
        return;
    }
    box = data->contactBox;
    if (box->type != BOX_ATTACK || other->contactBox->type != BOX_HURT) {
        return;
    }
    if (box->id != 4) {
        g_FreefallEnemyBody.hitBoxes |= 1 << (box->id - 1);
        g_FreefallEnemyBody.hitBy = other;
        return;
    }
    g_FreefallEnemyDodging = 1;
    dir = 0;
    if (other->contactBox->bounds.min[0] > 0) {
        if (other->contactBox->bounds.min[0] <
            data->contactBox->bounds.min[0]) {
            dir |= 2;
        } else {
            dir |= 1;
        }
    } else if (
        data->contactBox->bounds.min[0] < other->contactBox->bounds.min[0]) {
        dir |= 1;
    } else {
        dir |= 2;
    }
    if (other->contactBox->bounds.min[1] > 0) {
        if (other->contactBox->bounds.min[1] <
            data->contactBox->bounds.min[1]) {
            dir |= 8;
        } else {
            dir |= 4;
        }
    } else if (
        data->contactBox->bounds.min[1] < other->contactBox->bounds.min[1]) {
        dir |= 4;
    } else {
        dir |= 8;
    }
    if (dir & 2) {
        if (g_FreefallEnemyBody.velX < 64) {
            g_FreefallEnemyBody.velX += 24;
        }
    } else if (dir & 1) {
        if (g_FreefallEnemyBody.velX > -64) {
            g_FreefallEnemyBody.velX -= 24;
        }
    }
    if (dir & 8) {
        if (g_FreefallEnemyBody.velY < 64) {
            g_FreefallEnemyBody.velY += 24;
        }
    } else if (dir & 4) {
        if (g_FreefallEnemyBody.velY > -64) {
            g_FreefallEnemyBody.velY -= 24;
        }
    }
}

#define RIDE_ROUTINE_COUNT 17

static void (*s_RideRoutines[RIDE_ROUTINE_COUNT])(ScriptCtx*) = {
    RideInit,
    RidePlayerUpdate,
    RidePlayerContact,
    RideObstacleActorUpdate,
    RideEnemyUpdate,
    RideEnemyContact,
    RideMissileUpdate,
    RideMissileContact,
    FreefallInit,
    FreefallPlayerUpdate,
    FreefallPlayerContact,
    FreefallTrackSetLists,
    FreefallSegmentUpdate,
    FreefallObstacleUpdate,
    FreefallEnemyUpdate,
    FreefallEnemyContact,
    RideGruntUpdate,
};

void RideDispatch(ScriptCtx* ctx, s32 index) {
    if (index < 0 || index >= RIDE_ROUTINE_COUNT) {
        g_ErrorCount++;
        return;
    }
    s_RideRoutines[index](ctx);
}
