// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Opens the memory card events (software SwCARD 0xF4000001, hardware HwCARD
// 0xF0000011; IOE, ERROR, TIMEOUT and NEWCARD each), starts the card driver
// and enables the events.
void func_80055200(void) {
    EnterCriticalSection();
    D_800778F8 = OpenEvent(0xF4000001, 0x4, 0x2000, NULL);
    D_80077900 = OpenEvent(0xF4000001, 0x8000, 0x2000, NULL);
    D_80077908 = OpenEvent(0xF4000001, 0x100, 0x2000, NULL);
    D_8007790C = OpenEvent(0xF4000001, 0x2000, 0x2000, NULL);
    D_800778DC = OpenEvent(0xF0000011, 0x4, 0x2000, NULL);
    D_800778E0 = OpenEvent(0xF0000011, 0x8000, 0x2000, NULL);
    D_800778E8 = OpenEvent(0xF0000011, 0x100, 0x2000, NULL);
    D_800778EC = OpenEvent(0xF0000011, 0x2000, 0x2000, NULL);
    ExitCriticalSection();
    InitCARD(0);
    StartCARD();
    _bu_init();
    EnableEvent(D_800778F8);
    EnableEvent(D_80077900);
    EnableEvent(D_80077908);
    EnableEvent(D_8007790C);
    EnableEvent(D_800778DC);
    EnableEvent(D_800778E0);
    EnableEvent(D_800778E8);
    EnableEvent(D_800778EC);
}
