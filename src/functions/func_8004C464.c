// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "heap.h"

func_8004C8F0_Obj* func_8004C464(s32* pos) {
    func_8004C8F0_Obj* trail;

    trail = HeapAllocTop(sizeof(func_8004C8F0_Obj));
    if (trail != NULL) {
        trail->unk1 = -1;
        trail->unk0 = 0;
        trail->unk2 = 0x1E;
        trail->unk4[0] = pos[0] >> 12;
        trail->unk4[1] = pos[1] >> 12;
        trail->unk4[2] = pos[2] >> 12;
    }
    return trail;
}
