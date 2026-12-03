// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Returns the next frame of the stream (NULL on a timeout) and takes the
// frame size from its sector header, as Sony's strNext does.
u32* func_8005699C(D_80077AA0_Movie* dec, D_80074078_Entry* entry) {
    u32* addr;
    StHEADER* sector;
    s32 count = 300000;

    while (StGetNext(&addr, &sector)) {
        if (--count == 0) {
            return NULL;
        }
    }
    if (sector->frameCount >= entry->unk10) {
        D_80077AA0->unk48 = 1;
    }
    if (entry->mode == 0) {
        dec->rect[0].w = dec->rect[1].w = sector->width;
    } else {
        dec->rect[0].w = dec->rect[1].w = sector->width * 3 / 2;
    }
    dec->rect[0].h = dec->rect[1].h = sector->height;
    dec->slice.h = sector->height;
    return addr;
}
