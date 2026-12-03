// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Prints the CD music state ("TRCK %ld CUR %ld %2ld:%2ld" and the event
// flags of D_80077538), then clears the flags.
void func_8001D1F0(void) {
    sprintf(
        D_8007C7A8, D_80068960, D_80077A14, D_8007752C, D_80077530, D_80077534);
    func_80025F44(D_8007C7A8, 100, 20, 0);
    if (D_80077538 & 1) {
        func_80025F44(D_8006897C, 100, 30, 0);
    }
    if (D_80077538 & 4) {
        func_80025F44(D_80068988, 100, 40, 0);
    }
    if (D_80077538 & 8) {
        func_80025F44(D_80068994, 100, 50, 0);
    }
    if (D_80077538 & 2) {
        func_80025F44(D_800689A0, 100, 60, 0);
    }
    if (D_80077538 & 0x10) {
        func_80025F44(D_8007753C, 100, 70, 0);
    }
    if (D_80077538 & 0x20) {
        func_80025F44(D_800689AC, 100, 80, 0);
    }
    D_80077538 = 0;
}
