// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// Waits for the slice decoding to finish; on a timeout it flips to the other
// frame rectangle, as Sony's strSync does.
void func_80056924(D_80077AA0_Movie* dec) {
    s32 count = 300000;

    while (dec->isdone == 0) {
        if (--count == 0) {
            dec->isdone = 1;
            dec->rectid ^= 1;
            dec->slice.x = dec->rect[dec->rectid].x;
            dec->slice.y = dec->rect[dec->rectid].y;
        }
    }
    dec->isdone = 0;
}
