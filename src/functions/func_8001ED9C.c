// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "gte.h"

// Sets up the screen: the parameters of D_80081258, the GTE geometry, the two
// frame buffers of D_8007D2C0 (side by side when interlaced at 480 lines, one
// above the other otherwise) and the VRAM allocator.
void func_8001ED9C(u16 width, u16 height, s32 arg2) {
    u32 h;
    s32 interlace;
    s32 i;

    if (height == 480) {
        h = 240;
        interlace = 1;
    } else {
        h = height;
        interlace = 0;
    }
    D_80081258.unk0 = width;
    D_80081258.unk4 = width >> 1;
    D_80081258.unk6 = h >> 1;
    D_80081258.unkC = width - 1;
    D_80081258.unkE = height - 1;
    D_80081258.unk10 = 0x19;
    D_80081258.unk14 = 0x3FF;
    D_80081258.unk18 = 0x5000;
    D_80081258.unk2 = height;
    D_80081258.unk8 = 0;
    D_80081258.unkA = 0;
    switch (width) {
    case 320:
    default:
        D_80081258.unk1C = 0x105;
        break;
    case 512:
        D_80081258.unk1C = 0x1A2;
        break;
    case 640:
        D_80081258.unk1C = 0x20A;
        break;
    }
    func_800242D8(0x30, 0x24);
    gte_SetGeomOffset(D_80081258.unk4, D_80081258.unk6);
    gte_SetGeomScreen(D_80081258.unk1C);
    if (interlace) {
        SetDefDrawEnv(&D_8007D2C0[0].draw, 0, 0, width, h);
        SetDefDispEnv(&D_8007D2C0[0].disp, width, 0, width, h);
        SetDefDrawEnv(&D_8007D2C0[1].draw, width, 0, width, h);
        SetDefDispEnv(&D_8007D2C0[1].disp, 0, 0, width, h);
    } else {
        SetDefDrawEnv(&D_8007D2C0[0].draw, 0, 0, width, h);
        SetDefDispEnv(&D_8007D2C0[0].disp, 0, 0x100, width, h);
        SetDefDrawEnv(&D_8007D2C0[1].draw, 0, 0x100, width, h);
        SetDefDispEnv(&D_8007D2C0[1].disp, 0, 0, width, h);
    }
    for (i = 0; i < 2; i++) {
        D_8007D2C0[i].draw.tpage = width >> 6;
        D_8007D2C0[i].draw.dtd = 1;
        D_8007D2C0[i].draw.dfe = 0;
        D_8007D2C0[i].draw.isbg = 0;
        D_8007D2C0[i].draw.r0 = 0;
        D_8007D2C0[i].draw.g0 = 0;
        D_8007D2C0[i].draw.b0 = 0;
        D_8007D2C0[i].disp.isinter = interlace;
        D_8007D2C0[i].disp.isrgb24 = 0;
    }
    D_800778C8 = 0;
    func_800210F8();
    func_80021120(width);
}
