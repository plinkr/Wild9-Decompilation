// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Decodes the next movie frame; returns the display environment that shows
// it, or NULL once the movie is over or skipped.
DISPENV* func_80056E80(void) {
    D_80077AA0_Movie* dec;
    D_80074078_Entry* entry;
    s32 id;
    DISPENV* disp;
    // !FAKE: never used; the ROM frame has 8 more bytes than the locals need
    // (func_80056740 has the same slot).
    RECT unused;

    if (D_80077AA0->unk48 != 0) {
        return NULL;
    }
    if (D_80077AA0->unk64 > 0) {
        D_80077AA0->unk64--;
    } else {
        if (D_80077AA0->unk64 < 0 && (D_8007C788[0].unk4 & 0xFFFF0000)) {
            return NULL;
        }
        if (D_8007C788[0].unk4 & 0x20400000) {
            return NULL;
        }
    }
    dec = D_80077AA0;
    entry = &D_80074078[dec->unk60];
    DecDCTin(dec->vlcbuf[dec->vlcid], entry->mode);
    DecDCTout(D_80077AA0->imgbuf[D_80077AA0->imgid],
              (D_80077AA0->slice.w * ((D_80077AA0->slice.h + 15) & ~15)) >> 1);
    func_80056A90(D_80077AA0, entry);
    func_80056924(D_80077AA0);
    id = D_80077AA0->rectid ^ 1;
    disp = &dec->disp;
    disp->disp.x = D_80077AA0->rect[id].x - entry->unk14;
    disp->disp.y = D_80077AA0->rect[id].y - entry->unk18;
    disp->disp.w = entry->unk1C;
    disp->disp.h = entry->unk20;
    disp->screen.x = 0;
    disp->screen.y = 0;
    disp->screen.w = 256;
    disp->screen.h = 240;
    disp->isrgb24 = entry->mode;
    disp->isinter = 0;
    disp->pad0 = 0;
    disp->pad1 = 0;
    return disp;
}
