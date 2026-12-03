// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// DecDCTout callback: sends the decoded slice to VRAM and starts the next
// one, as Sony's strCallback does.
void func_80056740(void) {
    RECT rect;
    // !FAKE: never used; the ROM frame has 8 more bytes than `rect` needs.
    RECT unused;
    s32 id;
    s32 rest;

    if (D_80077AA0->unk38 != 0 && D_8007C2BC != 0) {
        StCdInterrupt();
        D_8007C2BC = 0;
    }
    id = D_80077AA0->imgid;
    rect = D_80077AA0->slice;
    D_80077AA0->imgid ^= 1;
    if (D_80077AA0->unk44 != 0 &&
        (rest = D_80077AA0->rect[D_80077AA0->rectid].w % D_80077AA0->slice.w) !=
            0) {
        D_80077AA0->unk44 = 0;
        D_80077AA0->slice.x += rest;
    } else {
        D_80077AA0->slice.x += D_80077AA0->slice.w;
    }
    if (D_80077AA0->slice.x < D_80077AA0->rect[D_80077AA0->rectid].x +
                                  D_80077AA0->rect[D_80077AA0->rectid].w) {
        DecDCTout(
            D_80077AA0->imgbuf[D_80077AA0->imgid],
            (D_80077AA0->slice.w * ((D_80077AA0->slice.h + 15) & ~15)) >> 1);
    } else {
        D_80077AA0->isdone = 1;
        D_80077AA0->unk44 = 1;
        D_80077AA0->rectid ^= 1;
        D_80077AA0->slice.x = D_80077AA0->rect[D_80077AA0->rectid].x;
        D_80077AA0->slice.y = D_80077AA0->rect[D_80077AA0->rectid].y;
    }
    LoadImage(&rect, D_80077AA0->imgbuf[id]);
}
