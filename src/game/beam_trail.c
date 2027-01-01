// SPDX-License-Identifier: AGPL-3.0-or-later
// The beam_trail module (BeamTrailAlloc to BeamTrailEmitSpark): see
// beam_trail.h.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "gte.h"
#include "prim.h"
#include "frame.h"
#include "camera.h"
#include "path.h"
#include "heap.h"
#include "rng.h"
#include "sprite_table.h"
#include "particle.h"
#include "beam_trail.h"

BeamTrail* BeamTrailAlloc(s32* pos) {
    BeamTrail* trail = HeapAllocTop(sizeof(BeamTrail));

    if (trail != NULL) {
        trail->count = -1;
        trail->first = 0;
        trail->spriteSlot = SHEET_BEAM;
        //! @bug `origin` is 20.12 everywhere else, so this seed is 4096 times
        //! too small. RigBeamStateUpdate replaces it, except with the beam's
        //! button held on Wex's first frame, before his points are filled:
        //! then only the oldest trail point takes it, which is never drawn
        //! but has an attack box on up to 9 frames (RigBeamAddCollisionBoxes).
        trail->origin[0] = pos[0] >> 12;
        trail->origin[1] = pos[1] >> 12;
        trail->origin[2] = pos[2] >> 12;
    }
    return trail;
}

// Moves the points one frame, each losing 1/16 of its speed and gaining 1/16 of
// its width, and then adds one at `start`, over the oldest once the ring is
// full. Neither the oldest point, which is not drawn, nor the newest moves: a
// point stays where it was added for one more frame.
void BeamTrailStepAndEmit(BeamTrail* trail, BeamTrailStart* start) {
    BeamTrailPoint* point;
    s32 i;
    // One variable for both branches: the ROM keeps it in $a1 in each.
    s32 cosine;

    for (i = trail->count - 1; i > 0; i--) {
        point = &trail->points[(trail->first + i) & (BEAM_TRAIL_SIZE - 1)];
        if (!(point->flags & TRAIL_POINT_FREE)) {
            s32 sinCos;
            s32 sine;

            PathMove(&point->pathState, point->vel[0], 0);
            point->pathState.y += point->vel[1];
            if (point->pathState.y > point->pathState.groundY) {
                point->pathState.y = point->pathState.groundY;
                if (point->vel[1] > 0) {
                    point->vel[1] = 0;
                }
            }
            if (point->pathState.y < point->pathState.ceilingY) {
                point->pathState.y = point->pathState.ceilingY;
                if (point->vel[1] < 0) {
                    point->vel[1] = 0;
                }
            }
            point->lateral += point->vel[2];
            sinCos = g_SinCosTable[point->pathState.angle & 0xFFF];
            sine = sinCos >> 16;
            cosine = (s16)sinCos;
            point->pos[0] =
                point->pathState.x + ((cosine * (point->lateral >> 6)) >> 6);
            point->pos[1] = point->pathState.y;
            point->pos[2] =
                point->pathState.z - ((sine * (point->lateral >> 6)) >> 6);
            point->halfWidth[0] = (cosine * (point->widthLateral >> 6) +
                                   sine * (point->widthAlong >> 6)) >>
                                  6;
            point->halfWidth[2] = (-sine * (point->widthLateral >> 6) +
                                   cosine * (point->widthAlong >> 6)) >>
                                  6;
        } else {
            if (trail->heldAngle != BEAM_TRAIL_NOT_HELD && i < 20) {
                // i < 20: once the ring is full, the point RigBeamStateUpdate
                // pins to the held actor (12 behind the newest) and the older
                // ones. Before that it also takes newer ones.
                s32 sinCos = g_SinCosTable[trail->heldAngle & 0xFFF];
                s32 sine = sinCos >> 16;

                cosine = (s16)sinCos;
                point->pos[0] -= ((trail->heldSpeed >> 6) * sine) >> 6;
                point->pos[1] += trail->heldSpeedY;
                point->pos[2] -= ((trail->heldSpeed >> 6) * cosine) >> 6;
            }
            point->pos[0] += point->vel[0];
            point->pos[1] += point->vel[1];
            point->pos[2] += point->vel[2];
            point->halfWidth[0] = point->widthAlong;
            point->halfWidth[2] = point->widthLateral;
        }
        point->widthAlong += point->widthAlong >> 4;
        point->halfWidth[1] += point->halfWidth[1] >> 4;
        point->widthLateral += point->widthLateral >> 4;
        point->vel[0] -= point->vel[0] >> 4;
        point->vel[1] -= point->vel[1] >> 4;
        point->vel[2] -= point->vel[2] >> 4;
    }
    if (trail->count < BEAM_TRAIL_SIZE - 1) {
        trail->count++;
    } else {
        trail->first++;
    }
    i = (trail->first + trail->count) & (BEAM_TRAIL_SIZE - 1);
    point = &trail->points[i];
    PathStateCopy(&g_PlayerData->pathState, &point->pathState);
    point->pos[0] = start->pos[0];
    point->pos[1] = start->pos[1];
    point->pathState.y = start->pos[1];
    point->pathState.height = 1;
    point->pathState.width = 0;
    point->pos[2] = start->pos[2];
    //! @bug `start` is in the path's axes and halfWidth in the world's. The
    //! turn above comes when the point first moves, so the newest two points
    //! are drawn unturned, and so is every TRAIL_POINT_FREE point. Unturned is
    //! right only on a path toward negative x, and z is mirrored even there.
    point->halfWidth[0] = start->halfWidth[0];
    point->halfWidth[1] = start->halfWidth[1];
    point->halfWidth[2] = start->halfWidth[2];
    point->vel[0] = start->vel[0];
    point->vel[1] = start->vel[1];
    point->vel[2] = start->vel[2];
    point->flags = 0;
    point->widthAlong = point->halfWidth[0];
    point->widthLateral = point->halfWidth[2];
    point->lateral = 0;
}

// EntityData.pauseDraw of the grabber: the trail as last drawn.
void BeamTrailPauseDraw(Entity* ent) {
    EntityData* data = ent->data;

    BeamTrailDraw(data->beamTrail, data->mainThread.regs[11]);
}

// One semi transparent quad between each two points, from the newest to the
// second oldest, with the frames of the sheet in turn. The grey starts at
// `brightness`: over the first 16 quads green and blue lose half of it (red a
// quarter, and only on the red beam), then each quad loses a quarter of all
// three.
void BeamTrailDraw(BeamTrail* trail, s32 brightness) {
    VECTOR color;
    VECTOR nextColor;
    VECTOR colorStep;
    VECTOR pos;
    SVECTOR corners[4];
    s32 otz;
    SpriteSheet* sheet;
    POLY_GT4* prim;
    SpriteFrame* frame;
    BeamTrailPoint* older;
    BeamTrailPoint* newer;
    s32 count = trail->count;
    s32 quad;
    s32 offset;
    s32 index;
    s16 frameIndex;

    if (count <= 0) {
        return;
    }
    sheet = g_SpriteTable[trail->spriteSlot].sheet;
    if (sheet == NULL) {
        return;
    }
    prim = HeapAllocTop(count * sizeof(POLY_GT4));
    if (prim == NULL) {
        return;
    }
    HeapFreeDeferred(prim);
    pos.vx = trail->origin[0] >> 12;
    pos.vy = trail->origin[1] >> 12;
    pos.vz = trail->origin[2] >> 12;
    gte_SetRotMatrix(g_CameraMatrix);
    RotateVectorLarge(&pos, &pos);
    pos.vx += g_CameraMatrix->t[0];
    pos.vy += g_CameraMatrix->t[1];
    pos.vz += g_CameraMatrix->t[2];
    gte_SetTransVector(&pos);
    color.vx = brightness;
    color.vy = brightness;
    color.vz = brightness;
    if (g_ScriptGlobals.vars.rigRedBeam) {
        colorStep.vx = -color.vx / 64;
    } else {
        colorStep.vx = 0;
    }
    colorStep.vy = -color.vy / 32;
    colorStep.vz = -color.vz / 32;
    quad = 0;
    frameIndex = 0;
    for (offset = trail->count - 1; offset > 0; offset--) {
        frame = &sheet->frames[frameIndex];
        frameIndex++;
        if (frameIndex >= sheet->frameCount) {
            frameIndex = 0;
        }
        index = trail->first + offset;
        older = &trail->points[index & (BEAM_TRAIL_SIZE - 1)];
        newer = &trail->points[(index + 1) & (BEAM_TRAIL_SIZE - 1)];
        if (quad >= 16) {
            nextColor.vx = color.vx - (color.vx >> 2);
            nextColor.vy = color.vy - (color.vy >> 2);
            nextColor.vz = color.vz - (color.vz >> 2);
            if (nextColor.vx < 0) {
                nextColor.vx = 0;
            }
            if (nextColor.vy < 0) {
                nextColor.vy = 0;
            }
            if (nextColor.vz < 0) {
                nextColor.vz = 0;
            }
        } else {
            nextColor.vx = color.vx + colorStep.vx;
            nextColor.vy = color.vy + colorStep.vy;
            nextColor.vz = color.vz + colorStep.vz;
        }
        corners[0].vx =
            (older->pos[0] - trail->origin[0] + older->halfWidth[0]) >> 12;
        corners[0].vy =
            (older->pos[1] - trail->origin[1] + older->halfWidth[1]) >> 12;
        corners[0].vz =
            (older->pos[2] - trail->origin[2] + older->halfWidth[2]) >> 12;
        corners[1].vx =
            (newer->pos[0] - trail->origin[0] + newer->halfWidth[0]) >> 12;
        corners[1].vy =
            (newer->pos[1] - trail->origin[1] + newer->halfWidth[1]) >> 12;
        corners[1].vz =
            (newer->pos[2] - trail->origin[2] + newer->halfWidth[2]) >> 12;
        corners[2].vx =
            (older->pos[0] - trail->origin[0] - older->halfWidth[0]) >> 12;
        corners[2].vy =
            (older->pos[1] - trail->origin[1] - older->halfWidth[1]) >> 12;
        corners[2].vz =
            (older->pos[2] - trail->origin[2] - older->halfWidth[2]) >> 12;
        corners[3].vx =
            (newer->pos[0] - trail->origin[0] - newer->halfWidth[0]) >> 12;
        corners[3].vy =
            (newer->pos[1] - trail->origin[1] - newer->halfWidth[1]) >> 12;
        corners[3].vz =
            (newer->pos[2] - trail->origin[2] - newer->halfWidth[2]) >> 12;
        gte_ldv3(&corners[0], &corners[1], &corners[2]);
        gte_rtpt();
        // setPolyGT4's code with the semi transparent bit; the link below
        // stores its length.
        setcode(prim, 0x3E);
        //! @bug Swapped: the older edge gets the brighter colour, so each quad
        //! brightens away from the Rig and the next starts two steps dimmer.
        prim->r0 = prim->r2 = color.vx;
        prim->g0 = prim->g2 = color.vy;
        prim->b0 = prim->b2 = color.vz;
        prim->r3 = prim->r1 = nextColor.vx;
        prim->g3 = prim->g1 = nextColor.vy;
        prim->b3 = prim->b1 = nextColor.vz;
        copyUV0Clut(prim, frame);
        copyUV1TPage(prim, frame);
        prim->v1 = frame->v0;
        prim->u2 = frame->u0;
        prim->v2 = frame->v1;
        copyUV3(prim, &frame->u1);
        gte_avsz3();
        gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
        gte_stotz(&otz);
        //! @bug The table has OT_LENGTH entries: a quad more than about
        //! 29000 units deep is linked past its end.
        if (otz > 0 && otz < 0x1000) {
            u32* ot;

            gte_ldv0(&corners[3]);
            gte_rtps();
            gte_stsxy(&prim->x3);
            // Linked by hand: addPrimLen swaps the registers of g_CurOt ($v0)
            // and otz ($a0).
            ot = g_CurOt;
            prim->tag = ot[otz] | 0x0C000000;
            ot[otz] = (u32)prim & 0xFFFFFF;
            prim++;
        }
        quad++;
        color.vx = nextColor.vx;
        color.vy = nextColor.vy;
        color.vz = nextColor.vz;
    }
}

// A particle with the sheet in sprite slot `slot`, at `from` or, when NULL, at
// the trail's oldest point, with up to `maxSpeed` units per frame on each axis.
// Slot 6, the normal beam's spark, is blue. RigBeamStateUpdate, the only
// caller, always passes a place on the held actor.
void BeamTrailEmitSpark(BeamTrail* trail, s32 slot, s32 maxSpeed, s32* from) {
    s32 pos[3];
    s32 vel[3];
    BeamTrailPoint* point;
    Particle* spark;

    if (trail->count > 0) {
        if (from != NULL) {
            pos[0] = from[0];
            pos[1] = from[1];
            pos[2] = from[2];
        } else {
            point = &trail->points[trail->first & (BEAM_TRAIL_SIZE - 1)];
            pos[0] = point->pos[0];
            pos[1] = point->pos[1];
            pos[2] = point->pos[2];
        }
        if (maxSpeed != 0) {
            vel[0] = FIXED(RngRange(-maxSpeed, maxSpeed));
            vel[1] = FIXED(RngRange(-maxSpeed, maxSpeed));
            vel[2] = FIXED(RngRange(-maxSpeed, maxSpeed));
        } else {
            vel[0] = 0;
            vel[1] = 0;
            vel[2] = 0;
        }
        spark = ParticleSpawn(slot, pos, vel, 0);
        if (spark != NULL) {
            spark->color.c.life = 32;
            if (slot == 6) {
                spark->color.c.r = 64;
                spark->color.c.g = 64;
                spark->color.c.b = 128;
                spark->color.c.step[0] = -2;
                spark->color.c.step[1] = -2;
                spark->color.c.step[2] = -4;
            } else {
                spark->color.c.r = 128;
                spark->color.c.g = 128;
                spark->color.c.b = 128;
                spark->color.c.step[0] = -4;
                spark->color.c.step[1] = -4;
                spark->color.c.step[2] = -4;
            }
            spark->accelX = -spark->velX >> 4;
            spark->accelY = 0x8000 - (spark->velY >> 4);
            spark->accelZ = -spark->velZ >> 4;
        }
    }
}
