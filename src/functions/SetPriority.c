// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

// Builds a mask bit setting primitive (GPU command 0xE6): `pbc` sets bit 1
// (skip pixels whose mask bit is set), `pbw` bit 0 (set it on drawn pixels).
void SetPriority(DR_PRIO* p, s32 pbc, s32 pbw) {
    ((P_TAG*)p)->len = 2;
    p->code[0] = (pbc ? 0xE6000002 : 0xE6000000) | (pbw != 0);
    p->code[1] = 0;
}
