// SPDX-License-Identifier: AGPL-3.0-or-later
// The particle_fx module (BoltSubdivide to SpawnGreenDrop): see particle_fx.h.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "gte.h"
#include "prim.h"
#include "camera.h"
#include "collision_box.h"
#include "frame.h"
#include "heap.h"
#include "particle.h"
#include "rng.h"
#include "sprite_table.h"
#include "world.h"
#include "particle_fx.h"

// The cells of a WaveGrid: their size in pixels and the angle the wave
// advances from one to the next on each axis.
#define WAVE_CELL 16
#define WAVE_PHASE_X 0x64
#define WAVE_PHASE_Y 0x50

#define WAVE_GRID_COUNT 3
#define WAVE_GRID_ROWS 5

// How far BoltSubdivide may move the middle point of a Bolt.
#define BOLT_AMPLITUDE 500

// Moves `speed` by `max` toward `want`, and keeps it within `max`.
#define BOLT_STEER(speed, want, max)                                           \
    if ((speed) < (want)) {                                                    \
        (speed) += (max);                                                      \
        if ((max) < (speed)) {                                                 \
            (speed) = (max);                                                   \
        }                                                                      \
    } else if ((want) < (speed)) {                                             \
        (speed) -= (max);                                                      \
        if ((speed) < -(max)) {                                                \
            (speed) = -(max);                                                  \
        }                                                                      \
    }

// PointBoltEnd draws the first one twice and the second once; nothing uses the
// third. No clip of the disc has that point, so the game never shows them.
BoltStrip g_BoltStrips[3] = {
    {4, 300, 0x806040, 13},
    {4, 50, 0x807870, 12},
    {8, 300, 0x806040, 12},
};

Bolt g_Bolt = {128, 512, 0, 3};

WaveGrid g_WaveGrids[WAVE_GRID_COUNT];

// Midpoint displacement: sets the point halfway between points[lo] and
// points[hi] to their mean, off by up to `amplitude` per axis, then does both
// halves with half the amplitude.
void BoltSubdivide(SVECTOR* points, s32 amplitude, s32 lo, s32 hi) {
    SVECTOR* from;
    SVECTOR* to;
    SVECTOR* middle;
    s32 mid;

    if (hi - lo < 2) {
        return;
    }
    mid = (lo + hi) >> 1;
    from = &points[lo];
    to = &points[hi];
    middle = &points[mid];
    middle->vx = ((from->vx + to->vx) >> 1) + RngRange(-amplitude, amplitude);
    middle->vy = ((from->vy + to->vy) >> 1) + RngRange(-amplitude, amplitude);
    middle->vz = ((from->vz + to->vz) >> 1) + RngRange(-amplitude, amplitude);
    BoltSubdivide(points, amplitude >> 1, lo, mid);
    BoltSubdivide(points, amplitude >> 1, mid, hi);
}

// Draws a bolt from `from` to `to` as quads between two jagged lines that meet
// at both ends, new ones on each call.
void BoltStripDraw(s32* from, s32* to, BoltStrip* strip) {
    SVECTOR edgeA[33];
    SVECTOR edgeB[33];
    VECTOR origin;
    s16 u[2];
    s16 v[2];
    s32 otz;
    POLY_FT4* prim;
    SpriteFrame* frame;
    u16 clut;
    u16 tpage;
    s32 i;
    u32* ot;
    SVECTOR* pointA;
    SVECTOR* pointB;
    // Each holds the last point, then the next one in the loop: with a pointer
    // for each use they get $v0 and $v1, not the ROM's $a1 and $a3.
    SVECTOR* nextA;
    SVECTOR* nextB;

    if (g_SpriteTable[strip->spriteSlot].sheet == NULL) {
        return;
    }
    prim = HeapAllocTop(strip->segments * sizeof(POLY_FT4));
    if (prim == NULL) {
        return;
    }
    HeapFreeDeferred(prim);
    pointA = edgeA;
    nextA = &pointA[strip->segments];
    pointA[0].vx = 0;
    pointA[0].vy = 0;
    pointA[0].vz = 0;
    nextA->vx = (to[0] - from[0]) >> 12;
    nextA->vy = (to[1] - from[1]) >> 12;
    nextA->vz = (to[2] - from[2]) >> 12;
    BoltSubdivide(pointA, strip->amplitude, 0, strip->segments);
    pointB = edgeB;
    nextB = &pointB[strip->segments];
    pointB[0].vx = 0;
    pointB[0].vy = 0;
    pointB[0].vz = 0;
    nextB->vx = (to[0] - from[0]) >> 12;
    nextB->vy = (to[1] - from[1]) >> 12;
    nextB->vz = (to[2] - from[2]) >> 12;
    BoltSubdivide(pointB, strip->amplitude, 0, strip->segments);
    frame = &g_SpriteTable[strip->spriteSlot].sheet->frames[0];
    u[0] = frame->u0;
    u[1] = frame->u1;
    v[0] = frame->v0;
    v[1] = frame->v1;
    clut = frame->clut;
    tpage = frame->tpage;
    origin.vx = from[0] >> 12;
    origin.vy = from[1] >> 12;
    origin.vz = from[2] >> 12;
    gte_SetRotMatrix(g_CameraMatrix);
    RotateVectorLarge(&origin, &origin);
    origin.vx += g_CameraMatrix->t[0];
    origin.vy += g_CameraMatrix->t[1];
    origin.vz += g_CameraMatrix->t[2];
    gte_SetTransVector(&origin);
    for (i = 0; i < strip->segments; i++) {
        nextA = pointA + 1;
        nextB = pointB + 1;
        gte_ldv3(pointA, nextA, pointB);
        gte_rtpt();
        gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
        gte_ldv0(nextB);
        gte_rtps();
        gte_stsxy(&prim->x3);
        gte_avsz4();
        gte_stotz(&otz);
        //! @bug The table has OT_LENGTH entries: a quad more than about
        //! 29000 units deep is linked past its end.
        if (otz > 0) {
            prim->tpage = tpage;
            prim->clut = clut;
            prim->u0 = u[0];
            prim->v0 = v[0];
            prim->u1 = u[1];
            prim->v1 = v[0];
            prim->u2 = u[0];
            prim->v2 = v[1];
            prim->u3 = u[1];
            prim->v3 = v[1];
            setRGBC0(prim, strip->color);
            if (frame->flags & SPRITE_FRAME_SEMI_TRANS) {
                prim->code = 0x2E;
            } else {
                prim->code = 0x2C;
            }
            // Linked by hand: addPrimLen changes the code.
            ot = g_CurOt;
            prim->tag = ot[otz] | 0x09000000;
            ot[otz] = (u32)prim & 0xFFFFFF;
            prim++;
        }
        pointA++;
        pointB++;
    }
}

// A spiral thrown from `pos` in a random direction, which spins, shrinks and
// turns green as it fades.
void SpawnSwirl(s32* pos, s32 speed, s32 scale) {
    s32 vel[3];
    Particle* node;

    vel[0] = speed;
    vel[1] = 0;
    vel[2] = 0;
    VectorRotateZ(vel, RngBelow(0x1000));
    VectorRotateX(vel, RngBelow(0x1000));
    vel[0] <<= 12;
    vel[1] <<= 12;
    vel[2] <<= 12;
    node = ParticleSpawn(
        9, pos, vel, PARTICLE_LOOP | PARTICLE_FADE_END | PARTICLE_SHRINK_END);
    if (node != NULL) {
        node->color.c.life = 60;
        node->color.c.step[0] = -8;
        node->color.c.step[1] = -4;
        node->color.c.step[2] = -8;
        node->spinZ = -0x28;
        node->scaleStep = -5;
        node->sprite->scale = scale;
    }
}

// A white spark thrown up from `pos`, which falls and fades.
void BoltEmitSpark(s32* pos) {
    s32 vel[3];
    s32 vy = -FIXED(64) - FIXED(RngNext() & 0x7F);
    Particle* node;

    vel[0] = 0;
    vel[1] = vy;
    vel[2] = 0;
    node =
        ParticleSpawn(SHEET_SPARK, pos, vel, PARTICLE_LOOP | PARTICLE_FADE_END);
    if (node != NULL) {
        node->color.c.life = 30;
        node->accelY = FIXED(32);
        node->color.c.r = 128;
        node->color.c.g = 128;
        node->color.c.b = 128;
        node->color.c.step[0] = -8;
        node->color.c.step[1] = -8;
        node->color.c.step[2] = -8;
    }
}

// Gives `bolt` a new random shape from `from` to `to`, at rest.
void BoltInit(Bolt* bolt, s32* from, s32* to) {
    s32 i;

    bolt->pos[0] = from[0] >> 12;
    bolt->pos[1] = from[1] >> 12;
    bolt->pos[2] = from[2] >> 12;
    bolt->points[0].vx = 0;
    bolt->points[0].vy = 0;
    bolt->points[0].vz = 0;
    bolt->points[BOLT_SEGMENTS].vx = (to[0] - from[0]) >> 12;
    bolt->points[BOLT_SEGMENTS].vy = (to[1] - from[1]) >> 12;
    bolt->points[BOLT_SEGMENTS].vz = (to[2] - from[2]) >> 12;
    BoltSubdivide(bolt->points, BOLT_AMPLITUDE, 0, BOLT_SEGMENTS);
    for (i = 0; i < BOLT_POINTS; i++) {
        bolt->vel[i].vx = 0;
        bolt->vel[i].vy = 0;
        bolt->vel[i].vz = 0;
    }
    bolt->timer = 0;
}

// Moves `bolt`, with its ends at `from` and `to`, draws it as a strip that goes
// from green to red, and one time in four drops a spark from it.
void BoltUpdateDraw(Bolt* bolt, s32* from, s32* to) {
    VECTOR pos;
    VECTOR diff;
    s16 u[2];
    s16 v[2];
    VECTOR color;
    VECTOR colorStep;
    s32 otz;
    POLY_FT4* prim;
    SpriteFrame* frame;
    u16 clut;
    u16 tpage;
    s32 i;
    s32 random;
    s32 index;
    u32* ot;
    SVECTOR* point;
    SVECTOR* target;
    BoltVelocity* vel;
    SVECTOR* pointA;
    SVECTOR* pointB;
    SVECTOR* nextA;
    SVECTOR* nextB;

    if (g_SpriteTable[16].sheet == NULL) {
        return;
    }
    prim = HeapAllocTop(BOLT_SEGMENTS * sizeof(POLY_FT4));
    if (prim == NULL) {
        return;
    }
    HeapFreeDeferred(prim);
    bolt->targets[BOLT_SEGMENTS].vx = (to[0] - from[0]) >> 12;
    bolt->targets[BOLT_SEGMENTS].vy = (to[1] - from[1]) >> 12;
    bolt->targets[BOLT_SEGMENTS].vz = (to[2] - from[2]) >> 12;
    bolt->points[BOLT_SEGMENTS].vx = bolt->targets[BOLT_SEGMENTS].vx;
    bolt->points[BOLT_SEGMENTS].vy = bolt->targets[BOLT_SEGMENTS].vy;
    bolt->points[BOLT_SEGMENTS].vz = bolt->targets[BOLT_SEGMENTS].vz;
    if (bolt->timer <= 0) {
        bolt->timer = bolt->reload;
        bolt->pos[0] = from[0] >> 12;
        bolt->pos[1] = from[1] >> 12;
        bolt->pos[2] = from[2] >> 12;
        bolt->targets[0].vx = 0;
        bolt->targets[0].vy = 0;
        bolt->targets[0].vz = 0;
        BoltSubdivide(bolt->targets, BOLT_AMPLITUDE, 0, BOLT_SEGMENTS);
    } else {
        bolt->timer--;
    }
    point = bolt->points;
    target = bolt->targets;
    vel = bolt->vel;
    for (i = 0; i < BOLT_POINTS; i++) {
        diff.vx = target->vx - point->vx;
        diff.vy = target->vy - point->vy;
        diff.vz = target->vz - point->vz;
        BOLT_STEER(vel->vx, diff.vx, bolt->maxSpeed);
        BOLT_STEER(vel->vy, diff.vy, bolt->maxSpeed);
        BOLT_STEER(vel->vz, diff.vz, bolt->maxSpeed);
        point->vx += vel->vx;
        point->vy += vel->vy;
        point->vz += vel->vz;
        point++;
        target++;
        vel++;
    }
    frame = &g_SpriteTable[16].sheet->frames[3];
    u[0] = frame->u0;
    u[1] = frame->u1;
    v[0] = frame->v0;
    v[1] = frame->v1;
    clut = frame->clut;
    tpage = frame->tpage;
    pos.vx = bolt->pos[0];
    pos.vy = bolt->pos[1];
    pos.vz = bolt->pos[2];
    gte_SetRotMatrix(g_CameraMatrix);
    RotateVectorLarge(&pos, &pos);
    pos.vx += g_CameraMatrix->t[0];
    pos.vy += g_CameraMatrix->t[1];
    pos.vz += g_CameraMatrix->t[2];
    gte_SetTransVector(&pos);
    color.vx = 0;
    color.vy = 128;
    color.vz = 64;
    colorStep.vx = 12;
    colorStep.vy = -8;
    colorStep.vz = -4;
    // The loop of BoltStripDraw with both pointers on one line of points: the
    // second edge is the first moved 4 pixels right and down, so a segment
    // along that diagonal is invisible. One pointer for both is shorter than
    // the ROM.
    pointA = bolt->points;
    pointB = bolt->points;
    for (i = 0; i < BOLT_SEGMENTS; i++) {
        // Both next addresses before the loads, as the ROM computes them.
        nextA = pointA + 1;
        nextB = pointB + 1;
        gte_ldv3(pointA, nextA, pointB);
        gte_rtpt();
        gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
        gte_ldv0(nextB);
        gte_rtps();
        gte_stsxy(&prim->x3);
        gte_avsz4();
        gte_stotz(&otz);
        //! @bug As in BoltStripDraw, no limit on the depth.
        if (otz > 0) {
            prim->tpage = tpage;
            prim->clut = clut;
            prim->x2 += 4;
            prim->y2 += 4;
            prim->x3 += 4;
            prim->y3 += 4;
            prim->u0 = u[0];
            prim->v0 = v[0];
            prim->u1 = u[1];
            prim->v1 = v[0];
            prim->u2 = u[0];
            prim->v2 = v[1];
            prim->u3 = u[1];
            prim->v3 = v[1];
            setRGBC0(prim, color.vx | (color.vy << 8) | (color.vz << 16));
            if (frame->flags & SPRITE_FRAME_SEMI_TRANS) {
                prim->code = 0x2E;
            } else {
                prim->code = 0x2C;
            }
            // Linked by hand: addPrimLen changes the code.
            ot = g_CurOt;
            prim->tag = ot[otz] | 0x09000000;
            ot[otz] = (u32)prim & 0xFFFFFF;
            prim++;
        }
        color.vx += colorStep.vx;
        color.vy += colorStep.vy;
        color.vz += colorStep.vz;
        pointA++;
        pointB++;
    }
    random = RngNext();
    if (!(random & 0x300)) {
        index = random & 0xF;
        pos.vx = FIXED(bolt->pos[0] + bolt->points[index].vx);
        pos.vy = FIXED(bolt->pos[1] + bolt->points[index].vy);
        pos.vz = FIXED(bolt->pos[2] + bolt->points[index].vz);
        BoltEmitSpark(&pos.vx);
    }
}

void BoltAddAttackBoxes(Bolt* bolt, EntityData* data) {
    KxpsBox box;
    s32 pos[3];
    SVECTOR* point;
    s32 i;

    pos[0] = FIXED(bolt->pos[0]);
    pos[1] = FIXED(bolt->pos[1]);
    pos[2] = FIXED(bolt->pos[2]);
    box.type = BOX_ATTACK;
    box.id = 100;
    box.halfX = 192;
    box.halfY = 192;
    box.halfZ = 192;
    point = bolt->points;
    for (i = 0; i < BOLT_POINTS; i++) {
        box.centerX.half = point->vx;
        box.centerY.half = point->vy;
        box.centerZ.half = point->vz;
        point++;
        CollisionBoxAdd(data, pos, &box);
    }
}

// A still, warm glow of random brightness that fades within 9 frames.
void SpawnWarmGlow(s32* pos, s32 scale) {
    s32 vel[3];
    Particle* node;
    // Also the fade step: a variable for each is shorter than the ROM.
    s32 random;

    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    node = ParticleSpawn(7, pos, vel, PARTICLE_FADE_END);
    if (node != NULL) {
        random = RngNext() & 0x1F;
        node->color.c.r = 128 - random;
        node->color.c.g = 112 - random;
        node->color.c.b = 96 - random;
        random = RngRange(-16, -12);
        node->color.c.step[0] = random;
        node->color.c.step[1] = random;
        node->color.c.step[2] = random;
        node->sprite->scale = scale;
    }
}

// The angle in two parts: as one expression GCC moves the vertex offsets out
// of the shifted part, which the ROM adds first.
static inline s32 WaveOffset(s32 a, s32 b) {
    return SINE((a + b) & 0xFFF) >> 9;
}

// Draws the frame of sprite slot 42 over a grid of `size[0]` by `size[1]`
// points, each moved up to 8 pixels by a sine wave that starts at `angle`.
// `pos`, the top left corner, is left at the bottom.
void WaveGridDraw(s32* angle, s32* pos, s32* size) {
    u16 uvStart[2];
    u16 uv[2];
    u16 uvStep[2];
    s32 rowPhase[2];
    s32 phase[2];
    POLY_FT4* prim;
    SpriteFrame* frame;
    u16 clut;
    u16 tpage;
    s32 left;
    s32 column;
    s32 row;

    if (g_SpriteTable[42].sheet == NULL) {
        return;
    }
    prim = HeapAllocTop(sizeof(POLY_FT4) * size[0] * size[1]);
    if (prim == NULL) {
        return;
    }
    HeapFreeDeferred(prim);
    frame = &g_SpriteTable[42].sheet->frames[0];
    tpage = frame->tpage;
    clut = frame->clut;
    rowPhase[0] = angle[0];
    rowPhase[1] = angle[1];
    uvStart[0] = frame->u0 << 8;
    uvStart[1] = frame->v0 << 8;
    uvStep[0] = ((frame->u1 << 8) - uvStart[0]) / (size[0] - 1);
    uvStep[1] = ((frame->v1 << 8) - uvStart[1]) / (size[1] - 1);
    phase[1] = rowPhase[1];
    for (row = size[1] - 1, uv[1] = uvStart[1]; row > 0; row--) {
        left = pos[0];
        phase[0] = rowPhase[0];
        for (column = size[0] - 1, uv[0] = uvStart[0]; column > 0; column--) {
            prim->x0 = pos[0] + WaveOffset(phase[0], phase[1] >> 2);
            prim->y0 = pos[1] + WaveOffset(phase[1], phase[0] >> 1);
            prim->x1 = pos[0] + WAVE_CELL +
                       WaveOffset(phase[0], (phase[1] >> 2) + WAVE_PHASE_X);
            prim->y1 =
                pos[1] + WaveOffset(phase[1], (phase[0] + WAVE_PHASE_X) >> 1);
            prim->x2 =
                pos[0] + WaveOffset(phase[0], (phase[1] + WAVE_PHASE_Y) >> 2);
            prim->y2 = pos[1] + WAVE_CELL +
                       WaveOffset(phase[1], (phase[0] >> 1) + WAVE_PHASE_Y);
            prim->x3 =
                pos[0] + WAVE_CELL +
                WaveOffset(
                    phase[0], ((phase[1] + WAVE_PHASE_Y) >> 2) + WAVE_PHASE_X);
            prim->y3 =
                pos[1] + WAVE_CELL +
                WaveOffset(
                    phase[1], ((phase[0] + WAVE_PHASE_X) >> 1) + WAVE_PHASE_Y);
            setRGBC0(prim, 0x404040);
            prim->u0 = uv[0] >> 8;
            prim->v0 = uv[1] >> 8;
            prim->u1 = (uv[0] + uvStep[0]) >> 8;
            prim->v1 = uv[1] >> 8;
            prim->u2 = uv[0] >> 8;
            prim->v2 = (uv[1] + uvStep[1]) >> 8;
            prim->u3 = (uv[0] + uvStep[0]) >> 8;
            prim->v3 = (uv[1] + uvStep[1]) >> 8;
            prim->tpage = tpage;
            prim->clut = clut;
            prim->code = 0x2E;
            addPrimLen(&g_CurOt[10], prim, 9);
            prim++;
            pos[0] += WAVE_CELL;
            phase[0] += WAVE_PHASE_X;
            uv[0] += uvStep[0];
        }
        pos[0] = left;
        pos[1] += WAVE_CELL;
        phase[1] += WAVE_PHASE_Y;
        uv[1] += uvStep[1];
    }
}

// One grid across the screen, and a narrower one at each side of it.
//! @bug `columns` counts points, one more than the cells: the first grid ends
//! 16 pixels before the right edge, and the one at the right 16 past it
//! instead of 32.
void WaveGridsInit(void) {
    WaveGrid* grid = g_WaveGrids;
    s32 i;

    grid->columns = (g_Screen.width >> 4) + 2;
    grid->rows = WAVE_GRID_ROWS;
    grid->phase[0] = 0;
    grid->phase[1] = 0;
    grid->pos[0] = -FIXED(32);
    grid->pos[1] = FIXED(190);
    grid->vel[0] = 0;
    grid->vel[1] = 0;
    grid++;
    for (i = 1; i < WAVE_GRID_COUNT; i++, grid++) {
        grid->columns = RngRange(
            g_WaveGrids[0].columns >> 1,
            (g_WaveGrids[0].columns >> 1) + (g_WaveGrids[0].columns >> 2));
        grid->rows = WAVE_GRID_ROWS;
        grid->phase[0] = RngRange(0xC8, 0x800);
        grid->phase[1] = RngRange(0xC8, 0x800);
        grid->pos[0] =
            FIXED((i & 1) * (g_Screen.width - grid->columns * WAVE_CELL + 32) +
                  ((i - 1) & 1) * -32);
        grid->pos[1] = FIXED((RngNext() & 0xF) + 190);
        grid->vel[0] = 0;
        grid->vel[1] = 0;
    }
}

void WaveGridsUpdateDraw(void) {
    s32 pos[2];
    s32 size[2];
    WaveGrid* grid;
    s32 i;

    for (i = 0, grid = g_WaveGrids; i < WAVE_GRID_COUNT; i++, grid++) {
        pos[0] = grid->pos[0] >> 12;
        pos[1] = grid->pos[1] >> 12;
        size[0] = grid->columns;
        size[1] = grid->rows;
        WaveGridDraw(grid->phase, pos, size);
        grid->pos[0] += grid->vel[0];
        grid->pos[1] += grid->vel[1];
        grid->phase[0] += 0x20;
        grid->phase[1] += 0x8;
        //! @bug Never true: the grids start at rest right of this, and only
        //! this block sets a speed.
        if (grid->pos[0] < -FIXED(200)) {
            grid->pos[0] = FIXED(320);
            grid->pos[1] = FIXED((RngNext() & 0x1F) + 170);
            grid->vel[0] = -0x400 - (RngNext() & 0x1FFF);
        }
    }
}

// A small green drop that falls from 6000 units above the player, up to 6000
// to each side.
void SpawnGreenDrop(void) {
    s32 pos[3];
    s32 vel[3];
    Particle* node;

    if (g_PlayerEntity == NULL) {
        return;
    }
    pos[0] = g_PlayerEntity->matrix.t[0] + FIXED(RngBelow(12000) - 6000);
    pos[1] = g_PlayerEntity->matrix.t[1] - FIXED(6000);
    pos[2] = g_PlayerEntity->matrix.t[2] + FIXED(RngBelow(12000) - 6000);
    vel[0] = FIXED(15);
    vel[1] = FIXED(230);
    vel[2] = 0;
    node = ParticleSpawn(SHEET_GLOW, pos, vel, PARTICLE_LOOP);
    if (node != NULL) {
        node->color.c.life = 32;
        node->color.c.r = 16;
        node->color.c.g = 48;
        node->color.c.b = 0;
        node->sprite->scale = 0x20;
    }
}
