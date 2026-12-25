// SPDX-License-Identifier: AGPL-3.0-or-later

#ifndef WILD9_GLOBALS_H
#define WILD9_GLOBALS_H

#include "types.h"
#include "decomp.h"
#include "psyq/libcd.h"
#include "psyq/libpad.h"
#include "psyq/libapi.h"
#include "psyq/libspu.h"
#include "psyq/libgpu.h"

extern s32 g_SinCosTable[];
extern volatile s32 Vcount;
extern s32 _spu_EVdma;
extern u32 _spu_keystat;
extern s32 _spu_trans_mode;
extern volatile s32 _spu_RQvoice;
extern volatile s32 _spu_RQmask;
extern u16 _spu_voice_centerNote[];
extern s32 _spu_env;
extern SpuUnion* _spu_RXX;
extern u16 _spu_tsa;
extern s32 _spu_transMode;
extern s32 _spu_mem_mode_plus;
extern s32 _spu_inTransfer;
extern volatile SpuTransferCallbackProc _spu_transferCallback;
extern s32 _spu_AllocBlockNum;
extern s32 _spu_AllocLastNum;
extern SPU_MALLOC* _spu_memList;
extern s32 _spu_rev_startaddr[];
extern CdlCB CD_cbsync;
extern CdlCB CD_cbready;
extern s32 CD_debug;
extern s32 CD_nopen;
extern u8 CD_pos[];
extern u8 CD_mode;
extern u8 CD_com;
extern s32 DS_active;
extern char* CD_comstr[];
extern char* CD_intstr[];
extern void (*_padFuncNextPort)(s32);
extern void (*_padFuncClrInfo)(PadInfo*);
extern u8 (*_padFuncGetTxd)(PadInfo*, s32);
extern void (*_padFuncCurrLimit)(PadInfo*);
extern s32 (*_padFuncPtr2Port)(PadInfo*);
extern PadInfo* (*_padFuncPort2Info)(s32);
extern s32 (*_padFuncSendAuto)(PadInfo*);
extern s32 (*_padFuncChkEng)(PadInfo*);
extern void (*_padFuncRecvAuto)(PadInfo*);
extern void (*_padFuncClrCmdNo)(PadInfo*);
extern void (*_padFuncSetGunPort)(void);
extern void (*_padFuncGetGunPos)(void);
extern PadInfo* _padInfoDir;
extern s32 _padIntExec;
extern s32 _padGunExec;
extern s32 _padSioChan;
extern s32 _padSioState;
extern s32 _padTotalCurr;
extern s32 _padModeMtap;
extern s32 _padChanStart;
extern s32 _padChanStop;
extern s32 _padFixResult[];
extern s32 (*padIntFunc[])(PadInfo*);
extern s32 g_PadReplayMode;
extern s32 g_ErrorCount;
extern u8* g_CameraModelLists;
extern CameraKey* g_CameraKeys;
extern s32 g_ProfVelocity;
extern s32 g_ProfMotion;
extern EntityData* g_PlayerData;
extern s32 g_ProfSpawnPoints;
extern s32 g_ProfCollision;
extern s32 g_InstanceColorCount;
extern s16 g_DbgActorsProcessed;
extern s32 g_ProfHudUpdate;
extern s32 g_ProfFrameReset;
extern s32 g_ProfWorldDraw;
extern s32 g_ProfBackgrounds;
extern s16 g_MeshCount;
extern u16 g_WorldInstanceCount;
extern s32 g_ProfCamera;
extern WorldInstance* g_WorldInstances;
extern s16 D_8007797C;
extern s32 g_ProfModelBoxes;
extern s32 g_ProfEntityDraw;
extern s32 g_ProfScripts;
extern s32 g_ProfTargets;
extern PathLink* g_PathLinks;
extern s32 g_ProfAnims;
extern s16 D_80077A5C;
extern u32* g_OrderingTables[];
extern s32 g_ProfProps;
extern u16 g_DbgActorPolysOnScreen;
extern u16 g_DbgWorldPolysOnScreen;
extern PathPoint* g_PathPoints;
extern s32 g_ProfLevelEffects;
extern s32 g_ParticleDrawCount;
extern s32 g_ProfPoints;
extern MeshNode* g_WorldMeshes[];
extern u32 Stframe_no;
extern u32 _startTime;
extern s16 Stsector_offset;
extern s32 StRgb24;
extern s32 StMode;
extern ScriptGlobals g_ScriptGlobals;
extern PadRumble g_PadRumbles[2];
extern void (*StFunc1)();
extern void (*StFunc2)();
extern PadBuffer g_PadBuffers[2];
extern s32 StCdIntrFlag;
extern PadInput g_Pads[];
extern u8 g_PrintBuffer[];
extern volatile u16 _spu_RQ[];
extern s32 StCHANNEL;
extern u32 StStartFrame;
extern s32 g_ShakeSource[];
extern s32 CChannel;
extern FrameEnv g_FrameEnvs[];
extern s32 StFinalSector;
extern s32 StEmu_Idx;
extern CameraPose g_CameraPose;
extern s32 g_CameraPosition[];
extern u32 _waitTime;
extern s32 StRingIdx1;
extern s32 StRingIdx2;
extern s32 StRingIdx3;
extern u32* StEmu_Addr;
extern u32 StEndFrame;
extern s32 StSTART_FLAG;
extern u32* StRingBase;
extern StHEADER* StRingAddr;
extern DIRENTRY g_CardFiles[];
extern ScreenParams g_Screen;
extern volatile s32 StRingSize;

// g_CurOt as the module of LightConeQuadDraw declared it, an array (the lines
// unit declares it so itself): GCC keeps its [0] read below the packet stores
// there, while the other modules read the scalar above them.
extern u32* DAT_800779A4[1];

// Sine of the angle `i`, the high half of its g_SinCosTable entry.
#define SINE(i) (g_SinCosTable[i] >> 16)

#endif
