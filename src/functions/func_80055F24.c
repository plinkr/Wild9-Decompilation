// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Builds the memory card file header for a save of D_800777A0 bytes.
void func_80055F24(void) {
    s32 i;

    memset((s8*)&D_8007D1C0, 0, sizeof(D_8007D1C0));
    D_8007D1C0.header.magic[0] = 'S';
    D_8007D1C0.header.magic[1] = 'C';
    D_8007D1C0.header.type = 0x11;
    D_8007D1C0.header.blocks =
        (D_800777A0 + sizeof(D_8007D1C0) * 2 + 0x1FFF) / 0x2000;
    D_8007D1C0.header.title = D_80074068;
    for (i = 0; i < 16; i++) {
        D_8007D1C0.header.clut[i] =
            D_80073FC8[i * 2] + (D_80073FC8[i * 2 + 1] << 8);
    }
}
