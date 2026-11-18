// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

// Builds a mask bit setting primitive (GPU command 0xE6).
void SetDrawStp(DR_STP* p, s32 pbw) {
    ((P_TAG*)p)->len = 2;
    p->code[0] = pbw ? 0xE6000001 : 0xE6000000;
    p->code[1] = 0;
}
