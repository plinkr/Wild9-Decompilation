// SPDX-License-Identifier: AGPL-3.0-or-later
// https://decomp.me/scratch/9GbwW

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "heap.h"
#include "particle.h"
#include "actor.h"

void func_8003D1C4(void) {
    s32 sp10[3];
    s32 sp20[3];
    s32 i;
    Particle** node;
    Entity* ent;
    EntityData* data;

    D_80077838 = 1;
    D_80077AFC = HeapAllocTop(D_80077A44->count * sizeof(VECTOR));
    D_8007792C = HeapAllocTop(D_80077A44->count * sizeof(VECTOR));
    D_80077848 = HeapAllocTop(D_80077A44->count * sizeof(s16));
    D_80077AC0 = HeapAllocTop(D_80077A44->count * sizeof(u16));
    D_80077B5C = HeapAllocTop(D_80077A44->count * sizeof(s16));
    if (D_80077A44 == &D_8006FA94) {
        D_80077B60 = HeapAllocTop(D_80077A44->count * sizeof(u16));
    }
    D_80077920 = HeapAllocTop(D_80077A44->count * sizeof(s16));
    D_80077A0C = HeapAllocTop(D_80077A44->count * sizeof(s16));
    D_80077AC4 = HeapAllocTop(0x400);

    sp10[0] = 0;
    sp10[1] = 0;
    sp10[2] = 0;
    sp20[0] = 0;
    sp20[1] = 0;
    sp20[2] = 0;

    node = D_8007C160;
    for (i = 0; i < 35; i++, node++) {
        ent = ActorCreate(0xE, 0);
        data = ent->data;
        data->unk160[0] = -1;
        data->unk160[1] = -1;
        data->unk160[2] = 0;
        data->flags.half[0] |= 0x104;
        data->props.flags &= ~0xC0;
        func_8003C104(ent);

        if (D_80077A44->unk40 == 1) {
            *node = ParticleSpawn(0x65, sp20, sp10, 1);
            (*node)->rotX = 0x400;
            (*node)->rotY = -D_80077808;
            (*node)->sprite->scale = 0x80;
        }
    }
}
