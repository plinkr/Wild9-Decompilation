// SPDX-License-Identifier: AGPL-3.0-or-later

// The beam_trail module (src/game/beam_trail.c): the trail of the Rig's beam
// (BeamTrail, in decomp.h), the only part of the beam that is drawn. The
// grabber's natives (RigBeamStateInit and RigBeamStateUpdate in
// script_native.c) allocate, step and draw it.

#ifndef WILD9_BEAM_TRAIL_H
#define WILD9_BEAM_TRAIL_H

#include "types.h"
#include "decomp.h"

// The point BeamTrailStepAndEmit adds: its place in the world, and its half
// width and speed in the axes of Wex's path, [0] along it, [1] down and [2]
// sideways. halfWidth[0] is positive backwards (BeamTrailPoint.widthAlong) and
// vel[0] forwards, so (halfWidth[0], halfWidth[1]) is perpendicular to the
// speed.
typedef struct {
    s32 pos[3];       /* 0x00 */
    s32 halfWidth[3]; /* 0x0C */
    s32 vel[3];       /* 0x18 */
} BeamTrailStart;

BeamTrail* BeamTrailAlloc(s32* pos);
void BeamTrailStepAndEmit(BeamTrail* trail, BeamTrailStart* start);
void BeamTrailPauseDraw(Entity* ent);
void BeamTrailDraw(BeamTrail* trail, s32 brightness);
void BeamTrailEmitSpark(BeamTrail* trail, s32 slot, s32 maxSpeed, s32* from);

#endif
