// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// One step of the card check of D_80077860 (0x10: card info, 0x20: card
// cleared, 0x40: card loaded); returns 7 while busy, 0 when done, else the
// state saved in D_800778A0.
s32 func_80055D20(void) {
    s32 result;

    if (D_80077A88 <= 0) {
        return D_800778A0;
    }
    result = 7;
    if (!(D_80077860 & 0x70)) {
        D_80077890 = 0;
        func_80055480();
        _card_info(D_800776C8);
        D_80077860 |= 0x10;
        return result;
    }
    if (D_80077860 & 0x10) {
        D_80077890 = 0x80;
        result = func_80055B98();
        switch (result) {
        case 3:
            func_80055538();
            if (_card_clear(D_800776C8) == 1) {
                D_80077860 = (D_80077860 & ~0x10) | 0x20;
            } else {
                result = 6;
            }
            break;
        case 0:
            D_80077860 = (D_80077860 & ~0x10) | 0x40;
            func_80055480();
            _card_load(D_800776C8);
            break;
        }
    }
    if (D_80077860 & 0x20) {
        D_80077890 = 0x100;
        result = func_80055C5C();
        if (result == 0) {
            D_80077860 = (D_80077860 & ~0x20) | 0x40;
            func_80055480();
            _card_load(D_800776C8);
        }
    }
    if (D_80077860 & 0x40) {
        D_80077890 = 0x180;
        result = func_80055B98();
        if (result == 3) {
            result = 4;
        }
    }
    if (result != 7) {
        D_80077860 &= ~0x70;
        if (result == 0) {
            return 0;
        }
        D_800778A0 = result;
        D_80077A88--;
    }
    return 7;
}
