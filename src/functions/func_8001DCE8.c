// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Updates a pad state from its raw buttons: the low half holds the buttons
// held, the high half those pressed this frame. Pad 0 is recorded to or
// replayed from D_80077B84 in modes 5 and 6 of D_8007754C.
void func_8001DCE8(D_8007C788_Pad* pad, u16 raw) {
    s32 buttons;
    s32 frame;
    s32 old;

    if (pad == D_8007C788 && D_8007754C == 6) {
        if (D_8007755C - D_800779DC >= D_80077B84[D_800777D8].unk0) {
            if (++D_800777D8 >= 10000) {
                D_800777D8 = 9999;
            }
        }
        buttons = func_8001DB68(D_8006A3E4, D_80077B84[D_800777D8].unk4);
    } else if (pad == D_8007C788 && D_8007754C == 5) {
        D_80077B84[D_800777D8].unk0 = frame = D_8007755C - D_800779DC;
        if (raw != D_80077B84[D_800777D8].unk4) {
            if (++D_800777D8 >= 10000) {
                D_800777D8 = 9999;
            }
            D_80077B84[D_800777D8].unk0 = frame;
            D_80077B84[D_800777D8].unk4 = raw;
        }
        buttons = func_8001DB68(D_8006A3E4, raw);
    } else {
        buttons = func_8001DB68(D_800779C8, raw);
    }
    old = pad->unk0;
    pad->unk0 = buttons | (((old ^ buttons) & buttons) << 16);
    buttons = func_8001DB68(D_8006A3E4, raw);
    old = pad->unk4;
    pad->unk4 = buttons | (((old ^ buttons) & buttons) << 16);
}
