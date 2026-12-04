// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// Maps a character code to its frame in a font sheet: ASCII from the space
// at frame 0, then the Latin-1 punctuation and capitals the font has.
u8 func_800257B0(u8 c) {
    if (c >= 0x80) {
        switch (c) {
        case 0x92:
            return 0x5B;
        case 0xAB:
            return 0x5C;
        case 0xBB:
            return 0x5D;
        case 0xBF:
            return 0x5E;
        case 0xC0:
            return 0x5F;
        case 0xC1:
            return 0x60;
        case 0xC2:
            return 0x61;
        case 0xC3:
            return 0x62;
        case 0xC4:
            return 0x63;
        case 0xC7:
            return 0x64;
        case 0xC8:
            return 0x65;
        case 0xC9:
            return 0x66;
        case 0xCA:
            return 0x67;
        case 0xCB:
            return 0x68;
        case 0xCC:
            return 0x69;
        case 0xCD:
            return 0x6A;
        case 0xCE:
            return 0x6B;
        case 0xCF:
            return 0x6C;
        case 0xD1:
            return 0x6D;
        case 0xD2:
            return 0x6E;
        case 0xD3:
            return 0x6F;
        case 0xD4:
            return 0x70;
        case 0xD6:
            return 0x71;
        case 0xD9:
            return 0x72;
        case 0xDA:
            return 0x73;
        case 0xDB:
            return 0x74;
        case 0xDC:
            return 0x75;
        case 0xA1:
            return 0x76;
        case 0xB0:
            return 0x77;
        case 0xDF:
            return 0x78;
        }
    }
    return c - 0x20;
}
