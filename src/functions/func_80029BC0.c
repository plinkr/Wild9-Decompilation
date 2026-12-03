// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// Collides the boxes of two objects: `arg0`/`arg2` select the box list
// (EntityData.unk314[1..3]) or, with 6, one box built around the object. Every
// overlapping pair (func_80029E54) is recorded in both objects and reported to
// func_80029EF4.
void func_80029BC0(s32 arg0, Entity* a, s32 arg2, Entity* b) {
    func_80027E24_Box boxA;
    func_80027E24_Box boxB;
    func_80027E24_Box* listA;
    func_80027E24_Box* listB;
    func_80027E24_Box* boxa;
    func_80027E24_Box* boxb;
    s32 countA;
    s32 countB;
    s32 i;
    s32 j;
    EntityData* dataA = a->data;
    EntityData* dataB = b->data;

    switch (arg0) {
    case 1:
    case 2:
    case 3:
        listA = dataA->unk314[arg0];
        countA = dataA->unk30C[arg0];
        break;
    case 6:
        listA = &boxA;
        listA->unk4 = arg0;
        listA->unk5 = 0;
        listA->unk6 = 0;
        listA->unk7 = 0;
        listA->unk8.min[0] = a->unk18.t[0] - (dataA->unk190.unk48 << 11);
        listA->unk8.max[0] = a->unk18.t[0] + (dataA->unk190.unk48 << 11);
        listA->unk8.max[1] = a->unk18.t[1];
        listA->unk8.min[1] = listA->unk8.max[1] - (dataA->unk190.unk36 << 12);
        listA->unk8.min[2] = a->unk18.t[2] - (dataA->unk190.unk48 << 11);
        listA->unk8.max[2] = a->unk18.t[2] + (dataA->unk190.unk48 << 11);
        countA = 1;
        break;
    default:
        return;
    }
    switch (arg2) {
    case 1:
    case 2:
    case 3:
        listB = dataB->unk314[arg2];
        countB = dataB->unk30C[arg2];
        break;
    case 6:
        listB = &boxB;
        listB->unk4 = arg2;
        listB->unk5 = 0;
        listB->unk6 = 0;
        listB->unk7 = 0;
        listB->unk8.min[0] = b->unk18.t[0] - (dataB->unk190.unk48 << 11);
        listB->unk8.max[0] = b->unk18.t[0] + (dataB->unk190.unk48 << 11);
        listB->unk8.max[1] = b->unk18.t[1];
        listB->unk8.min[1] = listB->unk8.max[1] - (dataB->unk190.unk36 << 12);
        listB->unk8.min[2] = b->unk18.t[2] - (dataB->unk190.unk48 << 11);
        listB->unk8.max[2] = b->unk18.t[2] + (dataB->unk190.unk48 << 11);
        countB = 1;
        break;
    default:
        return;
    }
    for (i = 0, boxa = listA; i < countA; i++, boxa = boxa->next) {
        for (j = 0, boxb = listB; j < countB; j++, boxb = boxb->next) {
            if (func_80029E54(&boxa->unk8, &boxb->unk8)) {
                dataA->unk3DC = boxa;
                dataB->unk3DC = boxb;
                dataA->unk3D8 = b;
                dataB->unk3D8 = a;
                func_80029EF4(dataA, arg0);
                func_80029EF4(dataB, arg2);
            }
        }
    }
}
