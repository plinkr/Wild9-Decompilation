// SPDX-License-Identifier: AGPL-3.0-or-later
// The commons whose module is not known: every module that uses one of the
// small ones reaches it as another module's (lui, not $gp), and nothing tells
// for the others. The sizes no access gives (g_CardFiles, g_WorldMeshes) are
// the room up to the next common. No code, and not one of the game's original
// files.

#include "types.h"
#include "decomp.h"
#include "globals.h"
#include "hud.h"

u8* g_CameraModelLists;
CameraKey* g_CameraKeys;
s32 g_ProfVelocity;
s32 g_ProfMotion;
EntityData* g_PlayerData;
s32 g_ProfSpawnPoints;
s32 g_ProfCollision;
s32 g_InstanceColorCount;
s16 g_DbgActorsProcessed;
s32 g_ProfHudUpdate;
s32 g_ProfFrameReset;
s32 g_ProfWorldDraw;
s32 g_ProfBackgrounds;
s16 g_MeshCount;
u16 g_WorldInstanceCount;
s32 g_ProfCamera;
WorldInstance* g_WorldInstances;
s16 D_8007797C;
s32 g_ProfModelBoxes;
s32 g_ProfEntityDraw;
s32 g_ProfScripts;
s32 g_ProfTargets;
PathLink* g_PathLinks;
s32 g_ProfAnims;
s16 D_80077A5C;
u32* g_OrderingTables[2];
s32 g_ProfProps;
u16 g_DbgActorPolysOnScreen;
u16 g_DbgWorldPolysOnScreen;
PathPoint* g_PathPoints;
s32 g_ProfLevelEffects;
s32 g_ParticleDrawCount;
s32 g_ProfPoints;
MeshNode* g_WorldMeshes[128];
ScriptGlobals g_ScriptGlobals;
PadRumble g_PadRumbles[2];
HudGauge g_BossGauge;
PadBuffer g_PadBuffers[2];
PadInput g_Pads[2];
u8 g_PrintBuffer[128];
s32 g_ShakeSource[3];
FrameEnv g_FrameEnvs[2];
CameraPose g_CameraPose;
s32 g_CameraPosition[3];
DIRENTRY g_CardFiles[18];
ScreenParams g_Screen;
