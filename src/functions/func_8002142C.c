// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "world.h"
#include "heap.h"

// Creates the camera object and clears its data block and the camera globals.
Entity* func_8002142C(void) {
    Entity* ent;
    CameraEntityData* data;
    s32 i;

    ent = EntityAlloc();
    ent->unkC.half[1] = 1;
    ent->data = data = HeapAlloc(sizeof(CameraEntityData));
    data->unkC = 0;
    data->unk10 = 0;
    data->unk14 = 0;
    data->unkA = 0;
    data->unk18 = 0;
    data->unk1C = 0;
    data->unk20 = 0x3E8000;
    data->unk6 = 0;
    data->unk4 = 0;
    data->unk8 = 0;
    for (i = 0; i < 3; i++) {
        data->unk3C[i] = 0;
        data->unk48[i] = 0;
        data->unk54[i] = 0;
        data->unk60[i] = 0;
    }
    D_8006C3A0[0] = 0;
    D_8006C3A0[1] = 0;
    D_8006C3A0[2] = 0;
    D_8006C394[0] = 0;
    D_8006C394[1] = 0;
    D_8006C394[2] = 0;
    D_8006C388[0] = 0;
    D_8006C388[1] = 0;
    D_8006C388[2] = 0;
    D_80077664 = NULL;
    D_80077668 = 0;
    D_8007766C = 0;
    D_8007799C = 0;
    D_80077A58 = 0;
    D_8007758C = 0;
    return ent;
}
