// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "heap.h"

// Allocates the decoding buffers and sets the two frame rectangles; returns 0
// when an allocation fails.
s32 func_80056B28(D_80077AA0_Movie* dec, D_80074078_Entry* entry) {
    s32 x;
    s32 y;

    if (entry->mode != 0) {
        dec->slice.w = 24;
        x = entry->unk14 * 3 / 2;
    } else {
        dec->slice.w = 16;
        x = entry->unk14;
    }
    y = entry->unk18;
    if ((dec->vlcbuf[0] = HeapAlloc(0x28000)) == NULL) {
        return 0;
    }
    if ((dec->vlcbuf[1] = HeapAlloc(0x28000)) == NULL) {
        return 0;
    }
    dec->vlcid = 0;
    if ((dec->imgbuf[0] = HeapAlloc(0x7800)) == NULL) {
        return 0;
    }
    if ((dec->imgbuf[1] = HeapAlloc(0x7800)) == NULL) {
        return 0;
    }
    dec->imgid = 0;
    dec->rectid = 0;
    dec->isdone = 0;
    dec->rect[0].x = x;
    dec->rect[0].y = y;
    dec->rect[1].x = x;
    dec->rect[1].y = entry->unk20 + y;
    dec->unk38 = entry->mode;
    dec->slice.x = x;
    dec->slice.y = y;
    return 1;
}
