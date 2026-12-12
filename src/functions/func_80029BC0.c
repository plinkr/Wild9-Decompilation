// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// Collides the boxes of two objects: `arg0`/`arg2` select the box list
// (EntityData.boxLists[1..3]) or, with 6, one box built around the object.
// Every overlapping pair (func_80029E54) is recorded in both objects and
// reported to func_80029EF4.
void func_80029BC0(s32 arg0, Entity* a, s32 arg2, Entity* b) {
    CollisionBox boxA;
    CollisionBox boxB;
    CollisionBox* listA;
    CollisionBox* listB;
    CollisionBox* boxa;
    CollisionBox* boxb;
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
        listA = dataA->boxLists[arg0];
        countA = dataA->boxCounts[arg0];
        break;
    case 6:
        listA = &boxA;
        listA->type = arg0;
        listA->unk5 = 0;
        listA->unk6 = 0;
        listA->unk7 = 0;
        listA->bounds.min[0] = a->matrix.t[0] - (dataA->props.width << 11);
        listA->bounds.max[0] = a->matrix.t[0] + (dataA->props.width << 11);
        listA->bounds.max[1] = a->matrix.t[1];
        listA->bounds.min[1] =
            listA->bounds.max[1] - (dataA->props.height << 12);
        listA->bounds.min[2] = a->matrix.t[2] - (dataA->props.width << 11);
        listA->bounds.max[2] = a->matrix.t[2] + (dataA->props.width << 11);
        countA = 1;
        break;
    default:
        return;
    }
    switch (arg2) {
    case 1:
    case 2:
    case 3:
        listB = dataB->boxLists[arg2];
        countB = dataB->boxCounts[arg2];
        break;
    case 6:
        listB = &boxB;
        listB->type = arg2;
        listB->unk5 = 0;
        listB->unk6 = 0;
        listB->unk7 = 0;
        listB->bounds.min[0] = b->matrix.t[0] - (dataB->props.width << 11);
        listB->bounds.max[0] = b->matrix.t[0] + (dataB->props.width << 11);
        listB->bounds.max[1] = b->matrix.t[1];
        listB->bounds.min[1] =
            listB->bounds.max[1] - (dataB->props.height << 12);
        listB->bounds.min[2] = b->matrix.t[2] - (dataB->props.width << 11);
        listB->bounds.max[2] = b->matrix.t[2] + (dataB->props.width << 11);
        countB = 1;
        break;
    default:
        return;
    }
    for (i = 0, boxa = listA; i < countA; i++, boxa = boxa->next) {
        for (j = 0, boxb = listB; j < countB; j++, boxb = boxb->next) {
            if (func_80029E54(&boxa->bounds, &boxb->bounds)) {
                dataA->unk3DC = boxa;
                dataB->unk3DC = boxb;
                dataA->contact = b;
                dataB->contact = a;
                func_80029EF4(dataA, arg0);
                func_80029EF4(dataB, arg2);
            }
        }
    }
}
