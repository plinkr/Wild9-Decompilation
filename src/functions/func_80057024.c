// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_80057024(void) {
    CdControl(0xB, 0, 0);
    DecDCToutCallback(0);
    StUnSetRing();
    CdControlB(9, 0, 0);
}
