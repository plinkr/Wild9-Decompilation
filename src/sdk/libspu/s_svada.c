// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSPU S_SVADA.OBJ.

#include "types.h"
#include "functions.h"
#include "globals.h"

// Any other mode is linear: a decrease for the sustain.
void SpuSetVoiceADSRAttr(s32 vNum, u16 ar, u16 dr, u16 sr, u16 rr, u16 sl,
                         s32 arMode, s32 srMode, s32 rrMode) {
    u16 adsr1;
    u16 adsr2;
    s32 mode = 0;
    s32 pos = vNum * 8;

    if (arMode == SPU_VOICE_EXPIncN) {
        mode = 0x8000;
    }
    adsr1 = ((ar & 0x7F) << 8) | ((dr & 0xF) << 4) | (sl & 0xF) | mode;
    adsr2 = ((sr & 0x7F) << 6) | (rr & 0x1F);
    _spu_RXX->raw[pos + 4] = adsr1;
    mode = 0x4000;
    switch (srMode) {
    case SPU_VOICE_LINEARIncN:
        mode = 0;
        break;
    case SPU_VOICE_EXPIncN:
        mode = 0x8000;
        break;
    case SPU_VOICE_EXPDec:
        mode = 0xC000;
        break;
    }
    if (rrMode == SPU_VOICE_EXPDec) {
        mode |= 0x20;
    }
    adsr2 |= mode;
    _spu_RXX->raw[pos + 5] = adsr2;
    spu_short_delay();
}
