// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Sets the envelope of voice `vNum`: attack, decay, sustain and release
 * rates, sustain level, and the attack (5 exponential), sustain (1 linear
 * increase, 5 exponential increase, 7 exponential decrease, else linear
 * decrease) and release (7 exponential) modes.
 */
void SpuSetVoiceADSRAttr(s32 vNum, u16 ar, u16 dr, u16 sr, u16 rr, u16 sl,
                         s32 arMode, s32 srMode, s32 rrMode) {
    u16 adsr1;
    u16 adsr2;
    s32 mode;
    s32 pos;

    pos = vNum * 8;
    mode = 0;
    if (arMode == 5) {
        mode = 0x8000;
    }
    adsr1 = ((ar & 0x7F) << 8) | ((dr & 0xF) << 4) | (sl & 0xF) | mode;
    adsr2 = ((sr & 0x7F) << 6) | (rr & 0x1F);
    D_80075E68->raw[pos + 4] = adsr1;
    mode = 0x4000;
    switch (srMode) {
    case 1:
        mode = 0;
        break;
    case 5:
        mode = 0x8000;
        break;
    case 7:
        mode = 0xC000;
        break;
    }
    if (rrMode == 7) {
        mode |= 0x20;
    }
    adsr2 |= mode;
    D_80075E68->raw[pos + 5] = adsr2;
    spu_short_delay();
}
