// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "pad_tables.h"

void func_8001DF7C(s32 port) {
    D_8007C230_Pad* buf = &D_8007C230[port];
    D_8007C788_Pad* pad = &D_8007C788[port];
    s32 state = PadGetState(port << 4);
    s32 buttons;

    if (port == 0) {
        if (state == 6) {
            D_8007B350.vars.unk60 = 10;
        } else if (D_8007B350.vars.unk60 > 0) {
            D_8007B350.vars.unk60--;
        }
    }
    if (state == 1 || D_800776F0[port] != buf->unk1) {
        D_800776E8[port] = 0;
    }
    D_800776F0[port] = buf->unk1;
    if (D_800776E8[port] == 0) {
        PadSetAct(port << 4, D_800776F8[port], 2);
        if (state == 2) {
            D_800776E8[port] = 1;
        } else if (
            state == 6 && PadSetActAlign(port << 4, g_PadActAlign) != 0) {
            D_800776E8[port] = 1;
        }
    }
    D_80077700[port] += D_80077708[port];
    if (D_80077700[port] >= 0xFF) {
        D_800776F8[port][0] = 1;
        D_80077700[port] -= 0xFF;
    } else {
        D_800776F8[port][0] = 0;
    }
    if (buf->unk0 == 0) {
        D_800779C8 = D_8006A3E4;
        if (port == 0 && !(D_8007B350.vars.unkC8 & 0x1000)) {
            switch (D_8007B350.vars.unk28) {
            case 1:
                D_800779C8 = D_8006A404;
                break;
            case 2:
                D_800779C8 = D_8006A424;
                break;
            }
        }
        switch (buf->unk1) {
        case 0x41:
            if (port == 0) {
                D_8007B350.vars.unk44 = 0;
            }
            buttons = (((buf->unk2 & 0xFF) << 8) | (buf->unk2 >> 8)) ^ 0xFFFF;
            func_8001DCE8(pad, buttons);
            func_8001DED4(pad);
            break;
        case 0x73:
            if (port == 0) {
                D_8007B350.vars.unk44 = 1;
            }
            pad->unk8 = func_8001DF48(buf->unk4, pad->unk8);
            pad->unkA = func_8001DF48(buf->unk5, pad->unkA);
            pad->unkC = func_8001DF48(buf->unk6, pad->unkC);
            pad->unkE = func_8001DF48(buf->unk7, pad->unkE);
            buttons =
                ((((buf->unk2 & 0xFF) << 8) | (buf->unk2 >> 8)) ^ 0xFFFF) &
                0xFFF;
            if (pad->unkC < 0) {
                buttons |= 0x8000;
            } else if (pad->unkC > 0) {
                buttons |= 0x2000;
            }
            if (pad->unkE < 0) {
                buttons |= 0x1000;
            } else if (pad->unkE > 0) {
                buttons |= 0x4000;
            }
            func_8001DCE8(pad, buttons);
            if (D_8007754C == 6) {
                func_8001DED4(pad);
            }
            break;
        default:
            if (port == 0) {
                D_8007B350.vars.unk44 = 2;
            }
            break;
        }
    } else if (buf->unk0 == 0xFF && port == 0) {
        D_8007B350.vars.unk44 = 3;
    }
}
