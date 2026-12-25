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

// g_RidePickupKind; the class variant is 13 plus the kind.
enum { RIDE_PICKUP_NONE = -1, RIDE_PICKUP_MISSILE = 0, RIDE_PICKUP_HOMING = 1 };

// g_RideObstacleVisibility.
enum {
    RIDE_OBSTACLE_HIDDEN = 0,
    RIDE_OBSTACLE_VISIBLE = 1,
    RIDE_OBSTACLE_SHOWN = 2,  // an actor has taken it
    RIDE_OBSTACLE_SKIPPED = 3 // in view, but no actor took it
};

// g_RideObstacleKinds. An obstacle starts as 0 or 1 (solid), 2 or 3 (launches
// a bike; 2 trips the beast) or, in level 6, 4; the code computes with these.
enum {
    RIDE_OBSTACLE_DESTROYED = 5,
    RIDE_OBSTACLE_FALLEN = 0x100,
    RIDE_OBSTACLE_GRUNT = 0x200, // a GRUNTA circles it
    RIDE_OBSTACLE_ENEMY_HIT = 0x400,
    RIDE_OBSTACLE_PLAYER_HIT = 0x800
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
// it by EntityData.unk160[0]). `trail` is a ring of particles, the next at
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
