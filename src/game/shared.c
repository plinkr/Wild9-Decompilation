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
s32 D_80077778;
s32 D_80077780;
EntityData* D_800777E0;
s32 D_800777E4;
s32 D_8007781C;
s32 g_InstanceColorCount;
s16 g_DbgActorsProcessed;
s32 D_80077874;
s32 D_80077878;
s32 D_800778B0;
s32 D_800778B4;
s16 g_MeshCount;
u16 g_WorldInstanceCount;
s32 D_8007795C;
WorldInstance* g_WorldInstances;
s16 D_8007797C;
s32 D_80077988;
s32 D_800779D8;
s32 D_80077A10;
s32 D_80077A30;
PathLink* g_PathLinks;
s32 D_80077A4C;
s16 D_80077A5C;
u32* g_OrderingTables[2];
s32 D_80077AB8;
u16 D_80077B30;
u16 D_80077B64;
PathPoint* g_PathPoints;
s32 D_80077BD4;
s32 g_ParticleDrawCount;
s32 D_80077BE4;
MeshNode* g_WorldMeshes[128];
D_8007B350_Union D_8007B350;
D_8007C100_Entry D_8007C100[2];
HudGauge g_BossGauge;
D_8007C230_Pad D_8007C230[2];
D_8007C788_Pad D_8007C788[2];
u8 D_8007C7A8[128];
s32 g_ShakeSource[3];
FrameEnv g_FrameEnvs[2];
CameraPose D_8007F6B0;
s32 g_CameraPosition[3];
DIRENTRY g_CardFiles[18];
D_80081258_Type D_80081258;
