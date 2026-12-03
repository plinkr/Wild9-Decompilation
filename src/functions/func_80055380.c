// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Closes the eight memory card events and stops the card driver.
void func_80055380(void) {
    EnterCriticalSection();
    CloseEvent(D_800778F8);
    CloseEvent(D_80077900);
    CloseEvent(D_80077908);
    CloseEvent(D_8007790C);
    CloseEvent(D_800778DC);
    CloseEvent(D_800778E0);
    CloseEvent(D_800778E8);
    CloseEvent(D_800778EC);
    ExitCriticalSection();
    StopCARD();
}
