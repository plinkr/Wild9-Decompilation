// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Plays CD audio track `track` (the last one requested when negative),
// clamped to the disc's audio tracks.
void func_8001D4DC(s32 track) {
    u8 mode[4];

    if (D_80077894 & 8) {
        D_80077A14 = track;
        D_8007752C = 0;
        return;
    }
    D_80077B68 = CdGetToc(D_8007BF68);
    D_8007BF68[D_80077B68 + 1] = D_8007BF68[0];
    if (track < 0) {
        track = D_80077A14;
    }
    if (track < 2) {
        track = 2;
    }
    if (track > D_80077B68) {
        track = D_80077B68;
    }
    D_80077A14 = track;
    D_8007752C = track;
    D_80077538 &= ~0x10;
    func_8001D344();
    CdControl(1, NULL, NULL);
    mode[0] = 5;
    CdControl(0xE, mode, NULL);
    CdControl(3, (u8*)&D_8007BF68[track], NULL);
    func_8001D418();
}
