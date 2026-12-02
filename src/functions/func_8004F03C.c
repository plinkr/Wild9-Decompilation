// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

// Installs the sound bank header `data` as bank 0 or 0x8000 and indexes its
// records by id. Loading bank 0 also releases bank 0x8000's tables.
void func_8004F03C(s32 bank, D_800776AC_Bank* data) {
    func_80050024_Sound* snd;
    s32 i;

    if (bank == 0) {
        if (D_800776B4 != NULL) {
            func_8001EA44(D_800776B4);
            D_800776B4 = NULL;
        }
        if (D_800776BC != NULL) {
            func_8001EA44(D_800776BC);
            D_800776BC = NULL;
        }
        if (D_800776B8 != NULL) {
            func_8001EA44(D_800776B8);
            D_800776B8 = NULL;
        }
        if (D_800776C0 != NULL) {
            func_8001EA44(D_800776C0);
            D_800776C0 = NULL;
        }
        D_800776AC = data;
        D_800776B4 = func_8001E920(data->unk0 * sizeof(func_80050024_Sound*));
        if (D_800776B4 == NULL) {
            exit(0);
        }
        D_800776BC = func_8001E920(data->unk0 * sizeof(s16));
        if (D_800776BC == NULL) {
            exit(0);
        }
        i = data->unk0;
        do {
            i--;
            D_800776B4[i] = NULL;
            D_800776BC[i] = 0;
        } while (i != 0);
        snd = data->unkC;
        do {
            D_800776B4[snd->unk0] = snd;
            i++;
            snd++;
        } while (i != data->unk4);
    } else {
        if (D_800776B8 != NULL) {
            func_8001EA44(D_800776B8);
            D_800776B8 = NULL;
        }
        if (D_800776C0 != NULL) {
            func_8001EA44(D_800776C0);
            D_800776C0 = NULL;
        }
        D_800776B0 = data;
        D_800776B8 = func_8001E920(data->unk0 * sizeof(func_80050024_Sound*));
        if (D_800776B8 == NULL) {
            exit(0);
        }
        D_800776C0 = func_8001E920(data->unk0 * sizeof(s16));
        if (D_800776C0 == NULL) {
            exit(0);
        }
        i = data->unk0;
        do {
            i--;
            D_800776B8[i] = NULL;
            D_800776C0[i] = 0;
        } while (i != 0);
        snd = data->unkC;
        do {
            D_800776B8[snd->unk0] = snd;
            i++;
            snd++;
        } while (i != data->unk4);
    }
}
