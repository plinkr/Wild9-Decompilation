// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

// Initializes the SPU and the sound driver state.
void func_8004EB38(void) {
    s32 i;

    SpuInit();
    D_80077EA0.mask = 0x2C3;
    D_80077EA0.mvol.left = 0x3FFF;
    D_80077EA0.mvol.right = 0x3FFF;
    D_80077EA0.cd.volume.left = 0x5FFF;
    D_80077EA0.cd.volume.right = 0x5FFF;
    D_80077EA0.cd.mix = 1;
    SpuSetCommonAttr(&D_80077EA0);
    D_80077ED0.mask = 0x13;
    D_80077ED0.voice = 0xFFFFFF;
    D_80077ED0.volume.left = 0;
    D_80077ED0.volume.right = 0;
    D_80077ED0.pitch = 0;
    SpuSetVoiceAttr(&D_80077ED0);
    D_80077720 = 0;
    D_80077724 = 0;
    D_80077728 = 0;
    D_80077738[0] = 0;
    D_8007773A[0] = 0;
    D_8007773C[0] = 0;
    D_800776AC = NULL;
    D_800776B0 = NULL;
    D_800776B4 = NULL;
    D_800776B8 = NULL;
    D_800776BC = NULL;
    D_800776C0 = NULL;
    i = 24;
    do {
        i--;
        D_80078090[i].unk4 = 0;
        D_80078090[i].unk0 = -1;
        D_80078090[i].unk10 = 0;
        D_80078090[i].volL = 0;
        D_80078090[i].volR = 0;
        D_80078090[i].unk1C = 0;
        D_80078090[i].unk20 = 0;
        D_80077F10[i][0] = 0;
        D_80077F10[i][1] = 0;
        D_80077F10[i][2] = 0;
        D_80077FD0[i][0] = 0;
        D_80077FD0[i][1] = 0;
        D_80077FD0[i][2] = 0;
    } while (i != 0);
    D_80077740 = 0;
    D_80077730[0] = 0;
    D_80077732[0] = 0;
    D_80077734[0] = 0;
}
