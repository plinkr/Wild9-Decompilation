// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Moves the points of an ATX2 chunk to its VRAM position and appends it to
// the list D_80077BD8.
void func_80020A8C(D_80077BD8_Atx* atx, RECT* rect) {
    D_80077BD8_Atx** link;
    D_80077BD8_Atx* node;
    D_80077BD8_Frame* frame;
    s32 i;

    if (atx->unk6 <= 0) {
        return;
    }
    atx->unk4 = 0;
    atx->unk5 = 0;
    frame = atx->unk14;
    for (i = 0; i < atx->unk6; i++, frame++) {
        frame->unk4 += rect->x;
        frame->unk6 += rect->y;
        frame->unk8 += rect->x;
        frame->unkA += rect->y;
        frame->unk10 += rect->x;
        frame->unk12 += rect->y;
        frame->unk14 += rect->x;
        frame->unk16 += rect->y;
    }
    link = &D_80077BD8;
    while ((node = *link) != NULL) {
        link = &node->next;
    }
    *link = atx;
    D_80077A80++;
}
