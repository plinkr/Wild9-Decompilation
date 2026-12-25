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
extern PathState* g_FocusPathState;
extern FrameEnv* g_SubmitDrawEnv;
extern u32* g_SubmitOt;
extern s16 g_SpriteDrawCount;

// The last word of the scratchpad (0x1F800000..0x1F8003FF).
#define SPAD_STACK_ADDR 0x1F8003FC

// Sony's macros to run with the stack in the scratchpad ("GTE Advanced Topics",
// March 1996 developers' conference), as in mgs_reversing's psxdefs.h: `addr`
// keeps the old $sp. GameMain has their instructions, one by one.
#define SetSpadStack(addr)                                                     \
    {                                                                          \
        __asm__ volatile("move $8,%0" : : "r"(addr) : "$8", "memory");         \
        __asm__ volatile("sw $29,0($8)" : : : "$8", "memory");                 \
        __asm__ volatile("addiu $8,$8,-4" : : : "$8", "memory");               \
        __asm__ volatile("move $29,$8" : : : "$8", "memory");                  \
    }

#define ResetSpadStack()                                                       \
    {                                                                          \
        __asm__ volatile("addiu $29,$29,4" : : : "$29", "memory");             \
        __asm__ volatile("lw $29,0($29)" : : : "$29", "memory");               \
    }

void IdleResetTimersTick(void);
void VSyncSubmitFrame(void);
void DrawSyncGpuTime(void);
void OtSkipEmptyEntries(s32* base, s32 count);
void DrawScreenBorder(void);
void GameMain(void);
s32 CamKeysClose(CameraKey* key, PathPoint* frame);
s32 CamKeysCloseUnused(CameraKey* key, PathPoint* frame);
void CamTweakSave(void);
void CamKeyCopyToNext(CameraKey* key, PathPoint* frame);
void CamKeysFillInterpolated(CameraKey* key, PathPoint* frame);
void CamKeysInterpolate(CameraKey* key, PathPoint* frame);
void CamTweakApply(void);
void CamKeysCopyForward(void);
void CamKeysResetPath(void);
void func_80011B24(void);
void ScreenFeedbackPulseDraw(void);
void AdjustDisplayPosition(void);
void RequestedPauseStart(void);
void RequestedPauseEnd(void);
void PauseMenuOpen(void);
void PauseMenuClose(void);
void PauseMenuUpdate(void);
void DebugOverlayDraw(void);
void SaveScreenshot(void);

#endif
