// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"
#include "main.h"

void func_80039CEC(s32 count) {
    D_80077670 = 1;
    g_ScreenFeedbackBlend = 1;
    g_ScreenFeedbackColor[0] = 0x60;
    g_ScreenFeedbackColor[1] = 0x20;
    g_ScreenFeedbackColor[2] = 0x20;
    D_80077974 = count;
    D_800779E0 = 0;
    D_800779E8 = 0;
    g_ScreenFeedbackScale = 0xE6;
    g_ScreenFeedbackDx = 0;
    g_ScreenFeedbackDy = 0;
}
