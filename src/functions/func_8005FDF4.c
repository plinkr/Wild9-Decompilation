// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

/**
 * StopPAD: calls DisablePAD, the BIOS StopPad (B0h 0x14) and
 * func_8005FEA4, then clears D_80075F44.
 */
void func_8005FDF4(void) {
    func_8005FFFC();
    func_8005FFA8();
    func_8005FEA4();
    D_80075F44 = 0;
}
