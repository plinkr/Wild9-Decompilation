// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

void func_80024CFC(void) {
    s32 i = 0;
    Entity** p = g_EntityLists;

    D_8007B350.vars.unk3D8 = 0;
    D_8007B350.vars.unk3DC = 0;
    D_8007B350.vars.unk3E0 = 0;
    D_8007B350.vars.unk3E4 = 0;
    D_8007B350.vars.unk3E8 = 0;
    D_8007B350.vars.unk3EC = 0;

    do {
        Entity* node = *p;

        if (node != NULL) {
            do {
                EntityData* data = node->data;

                data->unk400 = NULL;
                data->unk314[1] = NULL;
                data->unk30C[1] = 0;
                data->unk314[2] = NULL;
                data->unk30C[2] = 0;
                data->unk314[3] = NULL;
                data->unk30C[3] = 0;
                data->unk314[4] = NULL;
                data->unk30C[4] = 0;
                data->unk4.half[1] = data->unk4.half[0];
                node = node->next;
            } while (node != NULL);
        }

        i++;
        p++;
    } while (i < 15);
}
