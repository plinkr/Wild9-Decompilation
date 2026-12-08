// SPDX-License-Identifier: AGPL-3.0-or-later

// The main module (src/game/main.c): the main loop and its VSync and
// DrawSync callbacks, the pause menu, the screen feedback effect and the
// debug tools (overlay, CAMTWEAK, screenshots).

#ifndef WILD9_MAIN_H
#define WILD9_MAIN_H

#include "types.h"
#include "decomp.h"

// The screen feedback effect: the other framebuffer drawn over the frame,
// scaled by g_ScreenFeedbackScale / 256, moved by (g_ScreenFeedbackDx,
// g_ScreenFeedbackDy) and tinted by g_ScreenFeedbackColor (r, g, b).
// g_ScreenFeedbackBlend is -2 when off, -1 for opaque, else the semi
// transparency mode.
extern s32 g_ScreenFeedbackColor[3];
extern s32 g_ScreenFeedbackScale;
extern s32 g_ScreenFeedbackDx;
extern s32 g_ScreenFeedbackDy;
extern s32 g_ScreenFeedbackBlend;

extern s8 D_80077474[];
// Set once a frame is built: VSyncSubmitFrame then puts g_SubmitDrawEnv and
// draws g_SubmitOt, and clears it.
extern volatile s32 g_FrameReadyToSubmit;
extern func_80019718_State* D_8007748C;
extern D_8007D2C0_Env* g_SubmitDrawEnv;
extern u32* g_SubmitOt;
extern s16 D_80077B18;

void func_80010000(void);
void VSyncSubmitFrame(void);
void DrawSyncGpuTime(void);
void OtSkipEmptyEntries(s32* base, s32 count);
void DrawScreenBorder(void);
void func_80010334(void);
s32 CamKeysClose(func_80019718_Key* key, func_80019718_Frame* frame);
s32 func_80010C8C(func_80019718_Key* key, func_80019718_Frame* frame);
void CamTweakSave(void);
void func_800110F8(func_80019718_Key* key, func_80019718_Frame* frame);
void func_80011170(func_80019718_Key* key, func_80019718_Frame* frame);
void func_800111FC(func_80019718_Key* key, func_80019718_Frame* frame);
void func_80011678(void);
void func_80011880(void);
void func_80011A50(void);
void func_80011B24(void);
void ScreenFeedbackPulseDraw(void);
void AdjustDisplayPosition(void);
void ControllerPauseStart(void);
void ControllerPauseEnd(void);
void PauseMenuOpen(void);
void PauseMenuClose(void);
void PauseMenuUpdate(void);
void DebugOverlayDraw(void);
void SaveScreenshot(void);

#endif
