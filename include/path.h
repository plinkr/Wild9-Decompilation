// SPDX-License-Identifier: AGPL-3.0-or-later

// The path module (src/game/path.c): entities that follow the level's paths
// (CHDR headers, CPNT points, CLNK links), the camera keys of each point
// (CCAM) with the world models they show (CCMV), and an entity's target.

#ifndef WILD9_PATH_H
#define WILD9_PATH_H

#include "types.h"
#include "decomp.h"

extern s32 g_PathCount;
extern u8* g_InstanceColors;
extern PathHeader* g_Paths;

s32 PathTakeLink(PathState* state, PathHeader* path, PathPoint* point, s32 dir);
s32 PathStep(PathState* state, PathHeader* path, s32 count, s32* moved);
s32 PathStepInAir(PathState* state, PathHeader* path, s32 count, s32* moved);
void PathMove(PathState* state, s32 dist, s32 margin);
void EntityMoveOnPath(Entity* ent, EntityData* data);
void EntityApplyMotion(Entity* ent);
void EntityListsApplyMotion(void);
void PathPointEval(PathState* state);
void PathPlace(PathState* state, s16 pathIndex, s16 point, s16 step);
void PathsClear(void);
void PathStateInit(PathState* state, PathHeader* paths);
void PathStateCopy(PathState* src, PathState* dst);
s32 PathStateMeasure(PathState* from, PathState* to, EntityTarget* out);
void EntityListsTargetTick(void);
void EntityTargetUpdateNow(EntityData* data);
void EntityTargetUpdate(EntityData* data);
s32 func_80018F0C(PathState* state, s32* pos);
s32 PathDropDistance(PathState* state, u8 flags);
s32 PathEndPointDistance(PathState* state, s32 index);
s32 PathEndDistance(PathState* state, s8 mode);
s32 PathFindLedge(EntityData* data, PathLedge* out);
void CameraPathUpdate(EntityData* data, CameraPose* pose, s32 mode);
void* PathLinkDraw(
    PathHeader* path, PathPoint* point, VECTOR* origin, void* prim);
void PathsDraw(s32 all);
void WorldRenderPathModels(PathState* state);
void EntitySetPathPosition(Entity* ent, EntityData* data);

#endif
