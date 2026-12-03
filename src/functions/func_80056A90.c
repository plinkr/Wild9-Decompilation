// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// Decodes the VLC of the next frame into the other buffer, as Sony's
// strNextVlc does.
void func_80056A90(D_80077AA0_Movie* dec, D_80074078_Entry* entry) {
    u32* next;
    s32 count = 300000;

    while ((next = func_8005699C(dec, entry)) == NULL) {
        if (--count == 0) {
            return;
        }
    }
    dec->vlcid ^= 1;
    DecDCTvlc2(next, dec->vlcbuf[dec->vlcid], dec->unk40);
    StFreeRing(next);
}
