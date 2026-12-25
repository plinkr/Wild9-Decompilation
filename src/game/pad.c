// SPDX-License-Identifier: AGPL-3.0-or-later
// The pad module (func_8001D878 to func_8001DF7C).

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "frame.h"

// Button maps from the raw pad bits to the game's (func_8001DB68): the
// default one and the two that D_8007B350.vars.unk28 selects for pad 0.
static u16 D_8006A3E4[16] = {
    0x1000, 0x4000, 0x8000, 0x2000, 0x0010, 0x0080, 0x0020, 0x0040,
    0x0004, 0x0001, 0x0008, 0x0002, 0x0800, 0x0100, 0x0200, 0x0400,
};
static u16 D_8006A404[16] = {
    0x1000, 0x4000, 0x8000, 0x2000, 0x0008, 0x0004, 0x0020, 0x0010,
    0x0080, 0x0001, 0x0040, 0x0002, 0x0800, 0x0100, 0x0200, 0x0400,
};
static u16 D_8006A424[16] = {
    0x1000, 0x4000, 0x8000, 0x2000, 0x0020, 0x0010, 0x0040, 0x0080,
    0x0004, 0x0001, 0x0008, 0x0002, 0x0800, 0x0100, 0x0200, 0x0400,
};

// The actuator alignment func_8001DF7C passes to PadSetActAlign, and the mode
// word (5 records pad 0, 6 replays it), which other modules reach through
// lui/%lo, not $gp.
static u8 s_PadActAlign[6] = {0, 1, 0xFF, 0xFF, 0xFF, 0xFF};
s32 D_8007754C = 0;

// Per port tables. They lie in .sbss before the commons, among the `.lcomm`
// statics of each module, and func_8001DE60 reaches their second elements
// through $gp, which ASPSX does only for a symbol its module defines.
static u8 D_800776E8[2];
static s32 D_800776F0[2];
static u8 D_800776F8[2][2];
static s32 D_80077700[2];
static s32 D_80077708[2];

// Tentative definitions: commons in the ROM, reached through $gp here.
D_80077B84_Entry* D_80077B84;
s32 D_800777D8;
s32 D_800779DC;
u16* D_800779C8;

// The bodies of func_8001D96C and func_8001D9B8, which func_8001D8DC has
// inlined although it comes first. The u8 parameter is the `andi 0xFF`
// func_8001D8DC applies to its s32 arguments.
static inline void func_8001D96C_inline(s32 port, u8 value) {
    if ((D_8007B350.vars.unk2C != 0 && D_8007754C != 6) || value == 0) {
        D_80077708[port] = value;
    }
}

static inline void func_8001D9B8_inline(s32 port, u8 value) {
    if ((D_8007B350.vars.unk2C != 0 && D_8007754C != 6) || value == 0) {
        D_800776F8[port][1] = value;
    }
}

void func_8001D878(D_80077B84_Entry* buffer) {
    D_80077B84 = buffer;
    if (buffer != NULL) {
        D_8007754C = 2;
    } else {
        D_8007754C = 0;
    }
}

void func_8001D89C(void) {
    if (D_80077B84 != 0) {
        D_800777D8 = 0;
        D_8007754C |= 4;
        D_800779DC = g_LogicFrameCount;
    }
}

void func_8001D8D0(void) { D_8007754C = 0; }

void func_8001D8DC(s32 arg0, s32 arg1, s32 arg2) {
    func_8001D96C_inline(arg0, arg1);
    func_8001D9B8_inline(arg0, arg2);
}

void func_8001D96C(s32 arg0, u8 arg1) { func_8001D96C_inline(arg0, arg1); }

void func_8001D9B8(s32 arg0, u8 arg1) { func_8001D9B8_inline(arg0, arg1); }

void func_8001DA00(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        D_8007C100[i].unk0 = 0;
        D_8007C100[i].unk4 = 0;
        D_8007C100[i].unk8 = 0;
        D_8007C100[i].unkC = 0;
    }
}

void func_8001DA34(s32 index, s32 arg1, s32 value) {
    D_8007C100_Entry* entry;

    if (index < 2) {
        entry = &D_8007C100[index];
        if (value >= entry->unk0) {
            entry->unk0 = value;
            entry->unk4 = arg1;
        }
    }
}

void func_8001DA70(s32 index, s32 arg1, s32 value) {
    D_8007C100_Entry* entry;

    if (index < 2) {
        entry = &D_8007C100[index];
        if (value >= entry->unk8) {
            entry->unk8 = value;
            entry->unkC = arg1;
        }
    }
}

void func_8001DAAC(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (D_8007C100[i].unk4 != 0) {
            if (--D_8007C100[i].unk4 > 0) {
                func_8001D96C(i, D_8007C100[i].unk0);
            } else {
                func_8001D96C(i, 0);
                D_8007C100[i].unk0 = 0;
            }
        }
        if (D_8007C100[i].unkC != 0) {
            if (--D_8007C100[i].unkC > 0) {
                func_8001D9B8(i, D_8007C100[i].unk8);
            } else {
                func_8001D9B8(i, 0);
                D_8007C100[i].unk8 = 0;
            }
        }
    }
}

s32 func_8001DB68(u16* flags, u16 mask) {
    s32 result;

    result = (flags[0] & mask) != 0;
    if (flags[1] & mask) {
        result |= 0x2;
    }
    if (flags[2] & mask) {
        result |= 0x4;
    }
    if (flags[3] & mask) {
        result |= 0x8;
    }
    if (flags[7] & mask) {
        result |= 0x40;
    }
    if (flags[6] & mask) {
        result |= 0x20;
    }
    if (flags[4] & mask) {
        result |= 0x10;
    }
    if (flags[5] & mask) {
        result |= 0x80;
    }
    if (flags[9] & mask) {
        result |= 0x100;
    }
    if (flags[11] & mask) {
        result |= 0x200;
    }
    if (flags[8] & mask) {
        result |= 0x400;
    }
    if (mask & flags[10]) {
        result |= 0x800;
    }
    if (mask & flags[13]) {
        result |= 0x1000;
    }
    if (mask & flags[12]) {
        result |= 0x2000;
    }
    if (mask & flags[14]) {
        result |= 0x4000;
    }
    if (mask & flags[15]) {
        result |= 0x8000;
    }
    return result;
}

// Updates a pad state from its raw buttons: the low half holds the buttons
// held, the high half those pressed this frame. Pad 0 is recorded to or
// replayed from D_80077B84 in modes 5 and 6 of D_8007754C.
void func_8001DCE8(D_8007C788_Pad* pad, u16 raw) {
    s32 buttons;
    s32 frame;
    s32 old;

    if (pad == D_8007C788 && D_8007754C == 6) {
        if (g_LogicFrameCount - D_800779DC >= D_80077B84[D_800777D8].unk0) {
            if (++D_800777D8 >= 10000) {
                D_800777D8 = 9999;
            }
        }
        buttons = func_8001DB68(D_8006A3E4, D_80077B84[D_800777D8].unk4);
    } else if (pad == D_8007C788 && D_8007754C == 5) {
        D_80077B84[D_800777D8].unk0 = frame = g_LogicFrameCount - D_800779DC;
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

void func_8001DE60(s32 arg0) {
    if (arg0 == 0) {
        PadInitDirect((u8*)&D_8007C230[0], (u8*)&D_8007C230[1]);
        PadStartCom();
        D_800776F0[0] = D_8007C230[0].unk1;
        D_800776F0[1] = D_8007C230[1].unk1;
    }
    D_800776E8[0] = 0;
    D_800776E8[1] = 0;
    D_800776F8[0][0] = 0;
    D_800776F8[0][1] = 0;
    D_800776F8[1][0] = 0;
    D_800776F8[1][1] = 0;
    D_80077700[0] = 0;
    D_80077700[1] = 0;
    D_80077708[0] = 0;
    D_80077708[1] = 0;
}

void func_8001DED4(D_8007C788_Pad* pad) {
    s32 buttons = pad->unk0;

    if (buttons & 4) {
        pad->unkC = -0x80;
    } else if (buttons & 8) {
        pad->unkC = 0x80;
    } else {
        pad->unkC = 0;
    }
    buttons = pad->unk0;

    if (buttons & 1) {
        pad->unkE = -0x80;
    } else if (buttons & 2) {
        pad->unkE = 0x80;
    } else {
        pad->unkE = 0;
    }
    pad->unk8 = 0;
    pad->unkA = 0;
}

s32 func_8001DF48(s32 value, s32 range) {
    s32 inside;

    value -= 0x80;
    if (range == 0x80) {
        inside = (u32)(value + 0x22) < 0x45;
    } else {
        inside = (u32)(value + 0x20) < 0x41;
    }
    if (inside) {
        value = 0;
    }
    return value;
}

void func_8001DF7C(s32 port) {
    D_8007C230_Pad* buf = &D_8007C230[port];
    D_8007C788_Pad* pad = &D_8007C788[port];
    s32 state = PadGetState(port << 4);
    s32 buttons;

    if (port == 0) {
        if (state == PadStateStable) {
            D_8007B350.vars.unk60 = 10;
        } else if (D_8007B350.vars.unk60 > 0) {
            D_8007B350.vars.unk60--;
        }
    }
    if (state == PadStateFindPad || D_800776F0[port] != buf->unk1) {
        D_800776E8[port] = 0;
    }
    D_800776F0[port] = buf->unk1;
    if (D_800776E8[port] == 0) {
        PadSetAct(port << 4, D_800776F8[port], 2);
        if (state == PadStateFindCTP1) {
            D_800776E8[port] = 1;
        } else if (state == PadStateStable &&
                   PadSetActAlign(port << 4, s_PadActAlign) != 0) {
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
