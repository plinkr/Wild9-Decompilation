// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8001BBE0(Entity* ent) {
    ent->prev = NULL;
    ent->next = NULL;
    ent->unk8 = 0;
    ent->unkC.half[0] = 0;
    ent->unkC.half[1] = 0;
    ent->data = NULL;
    ent->unk14 = 0;
    ent->unk38.half[0] = 0x1000;
    ent->unk38.half[1] = 0x1000;
    ent->unk3C = 0x1000;
    ent->unk3E = 0;
    ent->unk40 = 0;
    ent->unk42 = 0;
    ent->unk44 = 0;
    ent->unk48 = 0;
    ent->unk4C = 0;
}
