// SPDX-License-Identifier: AGPL-3.0-or-later

// The particle_fx module (src/game/particle_fx.c): the jagged bolts of the
// frame points (entity_point.c), the particles that scattered model parts and
// the Rig's beam give off, and two effects a level turns on in vars.levelFlags,
// which stop while the game is paused. LEVEL_FLAG_WAVE_GRIDS draws the wave
// grids over the bottom of the screen; no script found on the disc sets it.
// LEVEL_FLAG_GREEN_DROPS runs SpawnGreenDrop each frame; only block 81 (level
// 7) sets it.

#ifndef WILD9_PARTICLE_FX_H
#define WILD9_PARTICLE_FX_H

#include "types.h"
#include "decomp.h"

// How BoltStripDraw draws a strip: `amplitude` is how far its middle point may
// stray on each axis (half of it for the middle of each half, and so on),
// `color` the word of a packet (blue, green, red) and `spriteSlot` the slot of
// g_SpriteTable whose first frame each segment shows.
typedef struct {
    u16 segments;   /* 0x00 */
    u16 amplitude;  /* 0x02 */
    s32 color;      /* 0x04 */
    u16 spriteSlot; /* 0x08 */
    u8 padA[0x2];   /* 0x0A */
} BoltStrip;

typedef struct {
    s16 vx; /* 0x00 */
    s16 vy; /* 0x02 */
    s16 vz; /* 0x04 */
} BoltVelocity;

#define BOLT_SEGMENTS 16
#define BOLT_POINTS (BOLT_SEGMENTS + 1)

// A bolt that BoltUpdateDraw moves and draws. Its points are relative to `pos`.
// Each call steers every point toward its target, at no more than `maxSpeed`
// per axis; every `reload` + 1 calls it picks new targets and moves `pos` to
// the start point. Nothing reads `unk2`.
typedef struct {
    s16 maxSpeed;                  /* 0x00 */
    s16 unk2;                      /* 0x02 */
    s16 timer;                     /* 0x04 */
    s16 reload;                    /* 0x06 */
    s32 pos[3];                    /* 0x08 */
    SVECTOR points[BOLT_POINTS];   /* 0x14 */
    SVECTOR targets[BOLT_POINTS];  /* 0x9C */
    BoltVelocity vel[BOLT_POINTS]; /* 0x124 */
} Bolt;

// A grid of `columns` by `rows` points that WaveGridDraw draws. `phase` is the
// angle of the wave on each axis; `pos` and `vel` are screen pixels (20.12).
typedef struct {
    s16 columns;  /* 0x00 */
    s16 rows;     /* 0x02 */
    s32 phase[2]; /* 0x04 */
    s32 pos[2];   /* 0x0C */
    s32 vel[2];   /* 0x14 */
} WaveGrid;

extern BoltStrip g_BoltStrips[3];

// The one Bolt of the game. Its callers run BoltInit before each
// BoltUpdateDraw, so nothing of it lasts from one frame to the next.
extern Bolt g_Bolt;

void BoltSubdivide(SVECTOR* points, s32 amplitude, s32 lo, s32 hi);
void BoltStripDraw(s32* from, s32* to, BoltStrip* strip);
void SpawnSwirl(s32* pos, s32 speed, s32 scale);
void BoltEmitSpark(s32* pos);
void BoltInit(Bolt* bolt, s32* from, s32* to);
void BoltUpdateDraw(Bolt* bolt, s32* from, s32* to);
void BoltAddAttackBoxes(Bolt* bolt, EntityData* data);
void SpawnWarmGlow(s32* pos, s32 scale);
void WaveGridDraw(s32* angle, s32* pos, s32* size);
void WaveGridsInit(void);
void WaveGridsUpdateDraw(void);
void SpawnGreenDrop(void);

#endif
