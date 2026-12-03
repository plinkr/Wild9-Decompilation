// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Runs the D_8006FCD8 handler of every spot of the objects in the 15 lists
// of D_80081218 that have flag 0x8 in unk190 and not 0x200 in unk4.
void func_8004E9A8(void) {
    Entity* ent;
    EntityData* data;
    func_80043764_Spot* spot;
    s32 i;
    s32 list;

    for (list = 0; list < 15; list++) {
        for (ent = D_80081218[list]; ent != NULL; ent = ent->next) {
            data = ent->data;
            if (data->unk4.half[0] & 0x200) {
                continue;
            }
            if (!(data->unk190.unk0 & 8)) {
                continue;
            }
            spot = data->unk334;
            for (i = 0; i < data->unk30C[5]; spot++, i++) {
                if (spot->unk0 < 0x4C) {
                    D_8006FCD8[spot->unk0](ent, data, spot);
                }
            }
        }
    }
}
