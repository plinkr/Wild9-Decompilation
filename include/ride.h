// SPDX-License-Identifier: AGPL-3.0-or-later

// The ride module (src/game/ride.c): the levels Wex rides through at a fixed
// place in view space while the world moves around him: on a hover bike or a
// beast (g_ScriptGlobals.vars.rideConfig 1 to 4) and in free fall. The scripts
// of its actors run it through op 0x98 (ScriptOpCallRide), which calls a
// routine of s_RideRoutines by index (RideDispatch); RideInit and FreefallInit
// set up each kind and pick its RideConfig, RideHudDraw draws the HUD gauges
// (LevelLogicFrame).
//
// Names: `Ride` is what both kinds share and the hover bike and the beast,
// `Freefall` free fall alone. A routine that an actor's main script runs ends
// in `Update`, one its attack script runs in `Contact`.

#ifndef WILD9_RIDE_H
#define WILD9_RIDE_H

#include "types.h"
#include "decomp.h"

// RideMissile.state.
enum {
    RIDE_MISSILE_FREE = 0,
    RIDE_MISSILE_LOWERING = 1, // from 160 to 96 above the player's position
    RIDE_MISSILE_HELD = 2,     // until fire is released or the player jumps
    RIDE_MISSILE_FLYING = 3
};

// g_RidePickupKind; added to EXTRA_LIFE_RIDE_MISSILE, the pickup's variant.
enum { RIDE_PICKUP_NONE = -1, RIDE_PICKUP_MISSILE = 0, RIDE_PICKUP_HOMING = 1 };

// g_RideObstacleVisibility.
enum {
    RIDE_OBSTACLE_HIDDEN = 0,
    RIDE_OBSTACLE_VISIBLE = 1,
    RIDE_OBSTACLE_SHOWN = 2,  // an actor has taken it
    RIDE_OBSTACLE_SKIPPED = 3 // in view, but no actor took it
};

// g_RideObstacleKinds. An obstacle starts as one of the first five, and the
// code computes with these. A and B are two looks: in level 6 two trees, a
// mound and a stump; in level 9 LOW_A is a tumbleweed, which trips the beast,
// and LOW_B a skull. SOLID_A and SOLID_B look the same in the other levels.
enum {
    RIDE_OBSTACLE_SOLID_A = 0,
    RIDE_OBSTACLE_SOLID_B = 1,
    RIDE_OBSTACLE_LOW_A = 2, // the low ones launch a bike
    RIDE_OBSTACLE_LOW_B = 3,
    RIDE_OBSTACLE_TOWER = 4, // level 6 only; solid
    RIDE_OBSTACLE_DESTROYED = 5,
    RIDE_OBSTACLE_FALLEN = 0x100,
    RIDE_OBSTACLE_GRUNT = 0x200, // a GRUNTA circles it
    RIDE_OBSTACLE_ENEMY_HIT = 0x400,
    RIDE_OBSTACLE_PLAYER_HIT = 0x800
};

// Sounds of the ride levels' banks, most named after their sample in W9.CDD.
// Another level may have another sample under the same number.
enum {
    SOUND_RIDE_EXPLOSION_B = 0x00,
    SOUND_RIDE_EXPLOSION_A = 0x34,
    SOUND_RIDE_PICKUP = 0x35,
    SOUND_RIDE_CRASH_TORTURE = 0x36,
    SOUND_RIDE_GRUNT_TORTURE = 0x37,
    SOUND_RIDE_BARK_HIT_1 = 0x38,
    SOUND_RIDE_BARK_HIT_2 = 0x39,
    SOUND_RIDE_BIKE_LOOP = 0x3A,
    SOUND_RIDE_ENEMY_JET_LOOP = 0x3B,
    SOUND_RIDE_BIKE_HIT_1 = 0x3C,
    SOUND_RIDE_BIKE_HIT_2 = 0x3D,
    SOUND_RIDE_HIT_ROCK = 0x3F,
    SOUND_RIDE_MISSILE_FIRE = 0x40,
    SOUND_RIDE_TREE_HIT = 0x42,
    SOUND_RIDE_SPLASH = 0x43,
    SOUND_RIDE_SLAM = 0x44,
    SOUND_RIDE_WOOSH_1 = 0x45,
    SOUND_RIDE_WOOSH_2 = 0x46,
    SOUND_RIDE_WOOSH_3 = 0x47,
    SOUND_RIDE_LAND = 0x4E,
    SOUND_RIDE_SIDE_HIT_1 = 0x4F,
    SOUND_RIDE_SIDE_HIT_2 = 0x50,
    SOUND_RIDE_SIDE_HIT_3 = 0x51,
    SOUND_RIDE_SIDE_HIT_4 = 0x52,
    SOUND_RIDE_MOMMY = 0x53,
    SOUND_RIDE_SWING = 0x54,
    SOUND_RIDE_BIKE_TURN = 0x55,
    SOUND_RIDE_HOMING_FIRE = 0x56,
    SOUND_RIDE_ROCKET_LAUNCH = 0x57,
    SOUND_RIDE_ROCKET_EXPLOSION = 0x58,
    SOUND_RIDE_FIRE_LOOP = 0x59,
    SOUND_RIDE_NO_AMMO = 0x5A,
    SOUND_RIDE_BURN_TORTURE = 0x5B,
    SOUND_RIDE_WEX_YEAH = 0x5C,
    SOUND_RIDE_WEX_LATER = 0x5D, // "wxhurt" in level 9
    SOUND_RIDE_LEVEL6_ENEMY_CATCH = 0x5E,
    SOUND_RIDE_LEVEL6_ENEMY_COME_ON = 0x60,
    SOUND_RIDE_LEVEL6_ENEMY_YEEHAW = 0x61,
    SOUND_RIDE_LEVEL6_ENEMY_HURT_1 = 0x62,
    SOUND_RIDE_LEVEL6_ENEMY_HURT_2 = 0x63,
    SOUND_RIDE_LEVEL6_ENEMY_DIE = 0x64,
    SOUND_RIDE_LEVEL6_ENEMY_DANG_1 = 0x65,
    SOUND_RIDE_LEVEL6_ENEMY_DANG_2 = 0x66,
    SOUND_RIDE_LEVEL3_ENEMY_LAUGH = 0x68,
    SOUND_RIDE_LEVEL3_ENEMY_DIE = 0x69,
    SOUND_RIDE_LEVEL3_ENEMY_HURT_1 = 0x6A,
    SOUND_RIDE_LEVEL3_ENEMY_HURT_2 = 0x6B,
    SOUND_RIDE_LEVEL3_ENEMY_NANA = 0x6C,
    SOUND_RIDE_SAW_LOOP = 0x6D,
    SOUND_RIDE_CACTUS_FALL = 0x6E,
    SOUND_RIDE_SAW_CUT = 0x6F,
    SOUND_RIDE_CACTUS_HIT = 0x71,
    SOUND_RIDE_DESERT_WIND_LOOP = 0x72,
    SOUND_RIDE_BEAST_FALL = 0x73,
    SOUND_RIDE_TUMBLEWEED = 0x74,
    SOUND_RIDE_ICE_SCRAPE_LOOP = 0x76,
    SOUND_RIDE_WEX_GIDDYUP = 0x77,
    SOUND_RIDE_WEX_YEEHAW = 0x78,
    SOUND_RIDE_WEX_TRIP_1 = 0x79,
    SOUND_RIDE_WEX_TRIP_2 = 0x7A,
    SOUND_RIDE_BEAST_BITE = 0x7B,
    SOUND_RIDE_LEVEL9_ENEMY_STEP_1 = 0x7C,
    SOUND_RIDE_LEVEL9_ENEMY_STEP_2 = 0x7D,
    SOUND_RIDE_LEVEL9_ENEMY_STEP_3 = 0x7E,
    SOUND_RIDE_LEVEL9_ENEMY_STEP_4 = 0x7F,
    SOUND_RIDE_LEVEL9_ENEMY_ATTACK = 0x80,
    SOUND_RIDE_LEVEL9_ENEMY_OUCH = 0x81,
    SOUND_RIDE_BEAST_STEP_1 = 0x82,
    SOUND_RIDE_BEAST_STEP_2 = 0x83,
    SOUND_RIDE_BEAST_STEP_3 = 0x84,
    SOUND_RIDE_BEAST_STEP_4 = 0x85,
    SOUND_RIDE_BEAST_TRIP = 0x86,
    SOUND_RIDE_BEAST_EAT = 0x87,
    SOUND_RIDE_BEAST_STOMP = 0x88,
    SOUND_RIDE_GRUNT_HIT_1 = 0x89,
    SOUND_RIDE_GRUNT_HIT_2 = 0x8A,
    SOUND_FREEFALL_BODY_SCRAPE_LOOP = 0x8B,
    SOUND_FREEFALL_ENEMY_SCRAPE_LOOP = 0x8E,
    SOUND_FREEFALL_SPARKS = 0x8F,
    SOUND_FREEFALL_GRUNT_YELL_1 = 0x99,
    SOUND_FREEFALL_GRUNT_YELL_2 = 0x9A,
    SOUND_FREEFALL_GRUNT_YELL_3 = 0x9B,
    SOUND_FREEFALL_ENEMY_FALL = 0x9D,
    SOUND_FREEFALL_WEX_JUMP = 0xA2,
    SOUND_FREEFALL_FIGHT_1 = 0xA3,
    SOUND_FREEFALL_FIGHT_2 = 0xA4,
    SOUND_FREEFALL_FIGHT_3 = 0xA5,
    SOUND_FREEFALL_FIGHT_4 = 0xA6,
    SOUND_FREEFALL_FIGHT_5 = 0xA7,
    SOUND_FREEFALL_FIGHT_6 = 0xA8,
    SOUND_FREEFALL_BOUNCE_1 = 0xAD,
    SOUND_FREEFALL_BOUNCE_2 = 0xAE,
    SOUND_FREEFALL_BOUNCE_3 = 0xAF,
    SOUND_FREEFALL_BOUNCE_4 = 0xB0,
    SOUND_FREEFALL_HERE_WE_GO = 0xB1,
    SOUND_FREEFALL_WEX_COME_HERE = 0xB7,
    SOUND_FREEFALL_WEX_OH_NO = 0xB8,
    SOUND_FREEFALL_BODY_WALL_1 = 0xB9,
    SOUND_FREEFALL_BODY_WALL_2 = 0xBA,
    SOUND_FREEFALL_PARACHUTE = 0xBB,
    SOUND_FREEFALL_BEAM_HIT = 0xC0,
    SOUND_FREEFALL_BODY_HIT_1 = 0xC1,
    SOUND_FREEFALL_BODY_HIT_2 = 0xC2,
    SOUND_FREEFALL_WEX_DISCO_1 = 0xC6,
    SOUND_FREEFALL_WEX_DISCO_2 = 0xC7,
    SOUND_FREEFALL_WEX_MAMA_1 = 0xC8,
    SOUND_FREEFALL_WEX_MAMA_2 = 0xC9,
    SOUND_FREEFALL_WEX_MAMA_3 = 0xCA,
    SOUND_FREEFALL_WEX_FALL = 0xCE,
    SOUND_FREEFALL_PROPELLER_LOOP = 0xCF
};

// Sprite sheets only the ride levels load.
enum {
    RIDE_SHEET_FLARE_A = 0x4D,
    RIDE_SHEET_FLARE_B = 0x4E,
    RIDE_SHEET_STAR = 0x4F,
    RIDE_SHEET_OBSTACLE_SHADOW = 0x65
};

// Parts of the actors' models, for EntityPartSwap. The mirror ones are flat,
// for the reflection.

// WEX and BOAT on the bike.
enum {
    RIDE_BIKE_PART_BODY = 0,
    RIDE_BIKE_PART_LEFT_POD = 2,
    RIDE_BIKE_PART_RIGHT_POD = 3,
    RIDE_BIKE_PART_MIRROR_BODY = 19,
    RIDE_BIKE_PART_MIRROR_LEFT_POD = 20,
    RIDE_BIKE_PART_MIRROR_RIGHT_POD = 21,
    RIDE_BIKE_PART_CRASHED_BODY = 22
};

// DBADDIE, another model in each level.
enum {
    RIDE_ENEMY_PART_VEHICLE = 0, // not in level 9
    RIDE_ENEMY_PART_LEVEL3_MIRROR = 14,
    RIDE_ENEMY_PART_LEVEL6_MIRROR = 19,
    RIDE_ENEMY_PART_LEVEL13_MIRROR = 9,
    FREEFALL_ENEMY_PART_LEVEL5_PARACHUTE = 13,
    FREEFALL_ENEMY_PART_LEVEL11_PARACHUTE = 3
};

// DTREE, the obstacles, another model in each level.
enum {
    RIDE_LEVEL3_PART_ROCKET = 0,
    RIDE_LEVEL3_PART_CRYSTAL = 1,
    RIDE_LEVEL3_PART_SPECKS = 2,
    RIDE_LEVEL3_PART_FLAMES = 3,
    RIDE_LEVEL6_PART_TRUNK = 0,    // the tree the player crashed into
    RIDE_LEVEL6_PART_TREE_FAR = 1, // three parts for each of the two trees
    RIDE_LEVEL6_PART_TREE_NEAR = 2,
    RIDE_LEVEL6_PART_MOUND = 7, // then the stump
    RIDE_LEVEL6_PART_LAMP = 10,
    RIDE_LEVEL6_PART_TOWER = 11,
    RIDE_LEVEL9_PART_CACTUS_FAR_A = 0,
    RIDE_LEVEL9_PART_CACTUS_FAR_B = 1,
    RIDE_LEVEL9_PART_CACTUS_MID = 2,
    RIDE_LEVEL9_PART_CACTUS_NEAR = 3,
    RIDE_LEVEL9_PART_STUMP = 4,
    RIDE_LEVEL9_PART_BRUSH = 5,
    RIDE_LEVEL9_PART_SKULL = 6,
    RIDE_LEVEL9_PART_TUMBLEWEED = 7,
    RIDE_LEVEL13_PART_SPIRE = 0,
    RIDE_LEVEL13_PART_MOUND = 1,
    RIDE_LEVEL13_PART_SPIRE_FAR_A = 2,
    RIDE_LEVEL13_PART_SPIRE_FAR_B = 3,
    RIDE_LEVEL13_PART_MOUND_FAR_A = 4,
    RIDE_LEVEL13_PART_MOUND_FAR_B = 5,
    RIDE_LEVEL13_PART_SPIRE_CRASHED = 6
};

// Clips (props.clipRequest) the code sets or tests; the s_*Clips tables give
// the one that follows each.

// WEX on the bike.
enum {
    RIDE_BIKE_CLIP_IDLE = 0,
    RIDE_BIKE_CLIP_HIT = 1, // thrown up by an obstacle, or beside it
    RIDE_BIKE_CLIP_WRECKED = 7,
    RIDE_BIKE_CLIP_CRASHED = 11 // flat against the obstacle
};

// WEX on the beast. The first jump is from the coast, the second from the run.
enum {
    RIDE_BEAST_CLIP_COAST = 0,
    RIDE_BEAST_CLIP_RUN = 3,
    RIDE_BEAST_CLIP_JUMP_START = 4,
    RIDE_BEAST_CLIP_JUMP_RISE = 5,
    RIDE_BEAST_CLIP_JUMP_TOP = 6,
    RIDE_BEAST_CLIP_JUMP_FALL = 7,
    RIDE_BEAST_CLIP_RUN_JUMP_START = 9,
    RIDE_BEAST_CLIP_RUN_JUMP_RISE = 10,
    RIDE_BEAST_CLIP_RUN_JUMP_TOP = 11,
    RIDE_BEAST_CLIP_RUN_JUMP_FALL = 12,
    RIDE_BEAST_CLIP_EAT = 15,
    RIDE_BEAST_CLIP_BITE = 16,
    RIDE_BEAST_CLIP_TRIP = 17,
    RIDE_BEAST_CLIP_DOWN = 18,
    RIDE_BEAST_CLIP_GET_UP = 19,
    RIDE_BEAST_CLIP_HURT = 21,
    RIDE_BEAST_CLIP_DEATH = 22,
    RIDE_BEAST_CLIP_DEAD = 23
};

// DBADDIE on a ride.
enum {
    RIDE_ENEMY_CLIP_IDLE = 0,
    RIDE_ENEMY_CLIP_TAUNT_A = 7,
    RIDE_ENEMY_CLIP_TAUNT_B = 10,
    RIDE_ENEMY_CLIP_THROWN = 13,
    RIDE_ENEMY_CLIP_HURT = 14,  // also while bounced high
    RIDE_ENEMY_CLIP_ATTACK = 15 // level 9
};

// WEX in the free fall. After a lunge comes its hold or, on contact, the push.
enum {
    FREEFALL_PLAYER_CLIP_IDLE = 0,
    FREEFALL_PLAYER_CLIP_DOWN_START = 1,
    FREEFALL_PLAYER_CLIP_DOWN = 2,
    FREEFALL_PLAYER_CLIP_GRAB_REACH = 8,
    FREEFALL_PLAYER_CLIP_GRAB_END = 9,
    FREEFALL_PLAYER_CLIP_ENTER_JUMP = 16,
    FREEFALL_PLAYER_CLIP_ENTER_WAIT = 17,
    FREEFALL_PLAYER_CLIP_ENTER_END = 18,
    FREEFALL_PLAYER_CLIP_GRAB_HOLD = 19,
    FREEFALL_PLAYER_CLIP_SCRAPE_LEFT_START = 22,
    FREEFALL_PLAYER_CLIP_SCRAPE_LEFT = 23,
    FREEFALL_PLAYER_CLIP_SCRAPE_LEFT_END = 24,
    FREEFALL_PLAYER_CLIP_SCRAPE_RIGHT_START = 25,
    FREEFALL_PLAYER_CLIP_SCRAPE_RIGHT = 26,
    FREEFALL_PLAYER_CLIP_SCRAPE_RIGHT_END = 27,
    FREEFALL_PLAYER_CLIP_LUNGE_LEFT_START = 28,
    FREEFALL_PLAYER_CLIP_PUSH_LEFT = 29,
    FREEFALL_PLAYER_CLIP_LUNGE_LEFT_END = 30,
    FREEFALL_PLAYER_CLIP_LUNGE_RIGHT_START = 31,
    FREEFALL_PLAYER_CLIP_PUSH_RIGHT = 32,
    FREEFALL_PLAYER_CLIP_LUNGE_RIGHT_END = 33,
    FREEFALL_PLAYER_CLIP_LUNGE_LEFT = 34,
    FREEFALL_PLAYER_CLIP_LUNGE_RIGHT = 35,
    FREEFALL_PLAYER_CLIP_PUSHED = 36,
    FREEFALL_PLAYER_CLIP_ENDING_1 = 37,
    FREEFALL_PLAYER_CLIP_ENDING_2 = 38,
    FREEFALL_PLAYER_CLIP_ENDING_3 = 39,
    FREEFALL_PLAYER_CLIP_DEATH = 40,
    FREEFALL_PLAYER_CLIP_DEAD = 41
};

// DBADDIE in the free fall.
enum {
    FREEFALL_ENEMY_CLIP_IDLE = 0,
    FREEFALL_ENEMY_CLIP_PARACHUTE_START = 1,
    FREEFALL_ENEMY_CLIP_PARACHUTE = 2,
    FREEFALL_ENEMY_CLIP_SCRAPE_RIGHT_START = 15,
    FREEFALL_ENEMY_CLIP_SCRAPE_RIGHT = 16,
    FREEFALL_ENEMY_CLIP_SCRAPE_RIGHT_END = 17,
    FREEFALL_ENEMY_CLIP_SCRAPE_LEFT_START = 18,
    FREEFALL_ENEMY_CLIP_SCRAPE_LEFT = 19,
    FREEFALL_ENEMY_CLIP_SCRAPE_LEFT_END = 20,
    FREEFALL_ENEMY_CLIP_HELD = 21,
    FREEFALL_ENEMY_CLIP_LUNGE_RIGHT_START = 22,
    FREEFALL_ENEMY_CLIP_LUNGE_RIGHT_END = 24,
    FREEFALL_ENEMY_CLIP_LUNGE_LEFT_START = 25,
    FREEFALL_ENEMY_CLIP_LUNGE_LEFT_END = 27
};

// Indices of EntityData.unk160 by class. In the ride levels no script touches
// these; elsewhere a class's scripts keep their own variables there.

// DTREE, an obstacle.
enum {
    RIDE_OBSTACLE_VAR_INDEX = 0, // in the g_RideObstacle arrays, or -1
    RIDE_OBSTACLE_VAR_PART = 1,  // the part shown, or -1
    // 0 for one of the 35 pooled actors, which take any visible obstacle, else
    // one already hit: 1 by the enemy, 2 by the player or destroyed.
    RIDE_OBSTACLE_VAR_HIT = 2,
    RIDE_OBSTACLE_VAR_LAUNCH_DELAY = 3 // level 3: frames before it flies up
};

// GRUNTA. RidePlayerContact reads it as RIDE_OBSTACLE_VAR_INDEX.
enum { RIDE_GRUNT_VAR_OBSTACLE = 0 };

// DBADDIE: 1 in the enemy's reflection.
enum { RIDE_ENEMY_VAR_IS_MIRROR = 0 };

// MISSILE1 and WEAPON1: index in g_RideMissiles.
enum { RIDE_MISSILE_VAR_SLOT = 0 };

// TUBEA: index in g_FreefallSegments.
enum { FREEFALL_SEGMENT_VAR_INDEX = 0 };

// The classes of s_FreefallObstacleClasses.
enum {
    FREEFALL_OBSTACLE_VAR_SEGMENT = 0,  // index in g_FreefallSegments
    FREEFALL_OBSTACLE_VAR_PASSED = 1,   // passSound has played
    FREEFALL_OBSTACLE_VAR_OFFSET_Z = 2, // from its segment, always 0
    FREEFALL_OBSTACLE_VAR_HIT_R = 3,    // the segment's hit colour, never read
    FREEFALL_OBSTACLE_VAR_HIT_G = 4,
    FREEFALL_OBSTACLE_VAR_HIT_B = 5
};

// g_FreefallHold: who holds or shoves whom.
enum {
    FREEFALL_HOLD_NONE = 0,
    FREEFALL_HOLD_GRAB = 1, // Wex holds the enemy
    FREEFALL_HOLD_PLAYER_PUSH = 2,
    FREEFALL_HOLD_ENEMY_PUSH = 3
};

// FreefallBody.lungeSide.
enum {
    FREEFALL_LUNGE_NONE = 0,
    FREEFALL_LUNGE_LEFT = 1,
    FREEFALL_LUNGE_RIGHT = 2
};

// FreefallBody.collided.
#define FREEFALL_COLLIDED_OBSTACLE 0x1
#define FREEFALL_COLLIDED_WALL 0x2

// Level descriptor, 0xF0 bytes, that g_RideConfig points to. By
// g_ScriptGlobals.vars.rideConfig, RideInit selects s_RideConfigLevel3,
// s_RideConfigLevel6, s_RideConfigLevel9 or s_RideConfigLevel13 and
// FreefallInit g_FreefallConfigLevel5 or g_FreefallConfigLevel11.
typedef struct {
    u8 bgR;                   /* 0x00 */
    u8 pad1[0x3];             /* 0x01 */
    u8 bgG;                   /* 0x04 */
    u8 pad5[0x3];             /* 0x05 */
    u8 bgB;                   /* 0x08 */
    u8 pad9[0x3];             /* 0x09 */
    s32 bgOriginY;            /* 0x0C */
    s32 hasStars;             /* 0x10 */
    s32 hasMissiles;          /* 0x14 */
    s32 hasObstacleLod;       /* 0x18 */
    s32 viewDepthOffset;      /* 0x1C */
    s32 hasLensFlare;         /* 0x20 */
    s32 obstacleCount;        /* 0x24 */
    s32 baseSpeed;            /* 0x28 */
    s32 maxSpeed;             /* 0x2C */
    s32 maxSpeedEasy;         /* 0x30 */
    s32 playerOffsetY;        /* 0x34 */
    s32 playerPitch;          /* 0x38 */
    s32 hasPlayerMirror;      /* 0x3C */
    s32 isBeast;              /* 0x40 */
    s32 enemyNearDist;        /* 0x44 */
    s32 enemyHits;            /* 0x48 */
    s32 hasEnemyMirror;       /* 0x4C */
    s32 exhaustCount;         /* 0x50 */
    s32 exhaustR;             /* 0x54 */
    s32 exhaustG;             /* 0x58 */
    s32 exhaustB;             /* 0x5C */
    s32 exhaustOffsets[3][3]; /* 0x60 */
    s32 enemyViewMargin;      /* 0x84 */
    s16* playerClips;         /* 0x88 */
    u16* enemyClips;          /* 0x8C */
    s32 hasParticles;         /* 0x90 */
    s32 particleSlot;         /* 0x94 */
    s32 particleScale;        /* 0x98 */
    s32 particleR;            /* 0x9C */
    s32 particleG;            /* 0xA0 */
    s32 particleB;            /* 0xA4 */
    s32 particleCount;        /* 0xA8 */
    s32 fillMaskX;            /* 0xAC */
    s32 fillOffsetX;          /* 0xB0 */
    s32 fillMaskY;            /* 0xB4 */
    s32 fillOffsetY;          /* 0xB8 */
    s32 fillMaskZ;            /* 0xBC */
    s32 fillOffsetZ;          /* 0xC0 */
    s32 spawnMaskX;           /* 0xC4 */
    s32 spawnOffsetX;         /* 0xC8 */
    s32 spawnMaskY;           /* 0xCC */
    s32 spawnOffsetY;         /* 0xD0 */
    s32 spawnMaskZ;           /* 0xD4 */
    s32 spawnOffsetZ;         /* 0xD8 */
    s32 spawnAddSpeed;        /* 0xDC */
    s32 particleStepX;        /* 0xE0 */
    s32 particleStepY;        /* 0xE4 */
    s32 particleStepZ;        /* 0xE8 */
    s32 particleFloorY;       /* 0xEC */
} RideConfig;

// 0x114-byte record of g_RideMissiles (two of them; RideMissileUpdate indexes
// it by RIDE_MISSILE_VAR_SLOT). `trail` is a ring of particles, the next at
// `trailIndex`, whose offsets from g_RidePosition sit in `trailOffsets`.
typedef struct {
    s32 x;                   /* 0x00 */
    s32 y;                   /* 0x04 */
    s32 z;                   /* 0x08 */
    u8 padC[0x4];            /* 0x0C */
    s32 heading;             /* 0x10 */
    s32 state;               /* 0x14 */
    s32 speed;               /* 0x18 */
    s32 homing;              /* 0x1C */
    s32 trailIndex;          /* 0x20 */
    s16 trailOffsets[20][4]; /* 0x24 */
    Particle* trail[20];     /* 0xC4 */
} RideMissile;

// Record FreefallNextSegment returns, kept per slot in g_FreefallSegments
// (FreefallSegmentUpdate).
typedef struct {
    s16 radius;        /* 0x00 */
    s16 part;          /* 0x02 */
    s16 ambientSound;  /* 0x04 */
    s16 angle;         /* 0x06 */
    s16 spin;          /* 0x08 */
    s16 unkA;          /* 0x0A */
    s16 obstacleType;  /* 0x0C */
    s16 passSound;     /* 0x0E */
    s16 hitSound;      /* 0x10 */
    s16 obstacleAngle; /* 0x12 */
    s16 obstacleSpin;  /* 0x14 */
    s16 hitR;          /* 0x16 */
    s16 hitG;          /* 0x18 */
    s16 hitB;          /* 0x1A */
} FreefallSegment;

// g_FreefallPlayerBody and g_FreefallEnemyBody, 0x80 bytes each:
// FreefallPlayerUpdate and FreefallSegmentUpdate use the same members of both.
typedef struct {
    s32 x;             /* 0x00 */
    s32 y;             /* 0x04 */
    s32 z;             /* 0x08 */
    u8 padC[0x4];      /* 0x0C */
    s32 velX;          /* 0x10 */
    s32 velY;          /* 0x14 */
    s32 unk18;         /* 0x18 */
    u8 pad1C[0x4];     /* 0x1C */
    EntityData* hitBy; /* 0x20 */
    s32 tubeRadius;    /* 0x24 */
    s32 tubeDiagonal;  /* 0x28 */
    s32 tubeSlopeNear; /* 0x2C */
    s32 tubeSlopeFar;  /* 0x30 */
    s32 isEnemy;       /* 0x34 */
    s32 segment;       /* 0x38 */
    s32 hitBoxes;      /* 0x3C */
    s32 unk40;         /* 0x40 */
    s32 scrapeVoice;   /* 0x44 */
    s32 scrapeFrames;  /* 0x48 */
    s32 turnsX;        /* 0x4C */
    s32 turnsZ;        /* 0x50 */
    s32 angleX;        /* 0x54 */
    s32 turnRateX;     /* 0x58 */
    s32 angleZ;        /* 0x5C */
    s32 turnRateZ;     /* 0x60 */
    s32 entering;      /* 0x64 */
    s32 dead;          /* 0x68 */
    s32 thrownFrames;  /* 0x6C */
    s32 recoilFrames;  /* 0x70 */
    s32 targetZ;       /* 0x74 */
    s32 collided;      /* 0x78 */
    s32 lungeSide;     /* 0x7C */
} FreefallBody;

void RideHudDraw(void);
void EntityPartsHideAll(Entity* ent);
void EntityPartsShowAll(Entity* ent);
void EntityPartSwap(Entity* ent, s32 showIndex, s32 hideIndex);
void RideWorldShiftX(s32 delta);
void RideWorldShiftZ(s32 delta);
void RideLensFlareReset(void);
void RideLensFlareUpdate(void);
void RideLensFlareCreate(void);
void RideStarsReset(void);
void RideStarsCreate(void);
void RideStarsUpdate(void);
void RideWeaponsReset(void);
void RideEnemyReset(void);
void RideObstacleShadowsUpdate(void);
void RideObstaclesInit(void);
void RideObstaclesCreate(void);
void RidePickupUpdate(void);
void RideParticleUpdate(Particle* node);
void RideParticlesSpawn(void);
void RideParticlesFill(void);
void RideExplosionSpawn(Entity* ent, s32* offset);
void RideObstacleExplosionSpawn(Entity* ent);
void RideSparksSpawn(Entity* ent, s32* offset, s32 side, s32 burst);
void RidePlayerExhaustSpawn(Entity* ent, s32* offset);
void RideEnemyExhaustSpawn(Entity* ent, s32* offset);
void RideSpraySpawn(Entity* ent, s32* offset, s32 shade);
void RideReset(void);
void RideInit(ScriptCtx* ctx);
void RideObstaclesUpdate(void);
void RideBurnSpawn(Entity* ent, s32 framesLeft);
void RidePlayerUpdate(ScriptCtx* ctx);
void RidePlayerContact(ScriptCtx* ctx);
s32 RideObstacleNextVisible(void);
void RideObstacleActorUpdate(ScriptCtx* ctx);
void RideGruntUpdate(ScriptCtx* ctx);
void RideEnemyUpdate(ScriptCtx* ctx);
void RideEnemyContact(ScriptCtx* ctx);
void RideMissileUpdate(ScriptCtx* ctx);
void RideMissileContact(ScriptCtx* ctx);
void FreefallSparksSpawn(Entity* ent, FreefallBody* body);
void FreefallBubbleUpdate(Particle* node);
void FreefallBubbleSpawn(s32* delta);
void FreefallHitBurstSpawn(Entity* ent, s16 r, s16 g, s16 b);
FreefallSegment* FreefallNextSegment(void);
void FreefallTrackReset(void);
void FreefallTrackCreate(void);
void FreefallBodyReset(FreefallBody* body);
void FreefallEnemyReset(void);
void FreefallObstacleCreate(s32 index);
void FreefallReset(void);
void FreefallInit(ScriptCtx* ctx);
s32 FreefallClampToTube(FreefallBody* body, s32* x, s32* y);
void FreefallBodyUpdate(FreefallBody* body, s32 takesHits);
void FreefallPlayerUpdate(ScriptCtx* ctx);
void FreefallPlayerContact(ScriptCtx* ctx);
void FreefallTrackSetLists(ScriptCtx* ctx);
void FreefallSegmentUpdate(ScriptCtx* ctx);
void FreefallObstacleUpdate(ScriptCtx* ctx);
void FreefallEnemyUpdate(ScriptCtx* ctx);
void FreefallEnemyContact(ScriptCtx* ctx);
void RideDispatch(ScriptCtx* ctx, s32 index);

#endif
