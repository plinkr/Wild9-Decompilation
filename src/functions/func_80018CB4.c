// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

void func_80018CB4(void) {
    s32 i = 0;
    Entity** p = D_80081218;

    do {
        Entity* node = *p;

        if (node != NULL) {
            do {
                EntityData* data = node->data;

                if (!(data->unk4.half[0] & 0x200) &&
                    data->unk3B4.unk0 != NULL) {
                    func_80018B7C_Out* out = &data->unk3B4;
                    EntityData* other = out->unk0->data;

                    if (other->unk0 != out->unk8) {
                        out->unk0 = NULL;
                    } else if (--data->unk190.unk2A <= 0) {
                        data->unk190.unk2A = data->unk190.unk28;
                        func_80018B7C(&data->unk2CC, &other->unk2CC, out);
                    }
                }
                node = node->next;
            } while (node != NULL);
        }

        i++;
        p++;
    } while (i < 15);
}
