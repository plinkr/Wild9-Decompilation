// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "heap.h"

BeamTrail* func_8004C464(s32* pos) {
    BeamTrail* trail;

    trail = HeapAllocTop(sizeof(BeamTrail));
    if (trail != NULL) {
        trail->count = -1;
        trail->first = 0;
        trail->spriteSlot = 0x1E;
        trail->origin[0] = pos[0] >> 12;
        trail->origin[1] = pos[1] >> 12;
        trail->origin[2] = pos[2] >> 12;
    }
    return trail;
}
