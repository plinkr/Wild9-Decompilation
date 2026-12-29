// SPDX-License-Identifier: AGPL-3.0-or-later

// The path module (src/game/path.c): entities that follow the level's paths
// (CHDR headers, CPNT points, CLNK links), the camera keys of each point
// (CCAM) with the world models they show (CCMV), and an entity's target.

#ifndef WILD9_PATH_H
#define WILD9_PATH_H

#include "types.h"
#include "decomp.h"

// PathDropDistance's flags: the ways it looks for a drop, and whether the end
// of the path counts as one.
#define PATH_DROP_BACK 0x1
#define PATH_DROP_FORWARD 0x2
#define PATH_DROP_END 0x80

// PathEndDistance's mode: the point of the path it measures to.
enum { PATH_END_FIRST, PATH_END_LAST, PATH_END_NEAREST };

// CameraPathUpdate's mode. The camera follows the entity's height above the
// ground only from 2500 on, and from 5000 on by half of it, without these.
#define CAMERA_PATH_SNAP 0x1         // the pose at once, not eased
#define CAMERA_PATH_TRACK_HIGH 0x2   // from 5000 on, by the whole height
#define CAMERA_PATH_TRACK_HEIGHT 0x4 // at any height, by the whole of it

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
