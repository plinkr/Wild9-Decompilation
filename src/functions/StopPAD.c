// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void StopPAD(void) {
    DisablePAD();
    StopPAD2();
    func_8005FEA4();
    D_80075F44 = 0;
}
