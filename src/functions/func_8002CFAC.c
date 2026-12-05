// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

// Selects entry `index` of D_8006E524 for `data` if its counter word in
// D_8007B350 is set; a negative index takes the first such entry. Entry 4
// stays selected while unk3C0 is set.
void func_8002CFAC(EntityData* data, s8 index) {
    D_8006E524_Entry* entry;
    s32 i;

    if (D_8007B350.vars.unk3C0 == 0 || data->unk160[0] != 4) {
        if (index >= 0) {
            if (index < 6) {
                entry = &D_8006E524[index];
                if (D_8007B350.words[entry->unk2] != 0) {
                    data->unk160[0] = index;
                }
            }
        } else {
            for (i = 0; i < 6; i++) {
                if (D_8007B350.words[D_8006E524[i].unk2] != 0) {
                    data->unk160[0] = i;
                    break;
                }
            }
        }
    }
    D_8007B350.vars.unkE4 = data->unk160[0];
}
