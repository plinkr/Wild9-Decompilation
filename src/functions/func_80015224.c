// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "frame.h"
#include "main.h"
#include "tiles.h"

s32 func_80015224(void) {
    RECT rect;
    D_80069E1C_Entry* level;
    s32* offsets;
    s32 i;
    s32 x;
    s32 y;

    func_8001D8DC(0, 0, 0);
    func_8001D8DC(1, 0, 0);
    if (D_8007B350.vars.unk4 >= 0x2D) {
        return 0;
    }
    D_8007B350.vars.unkC8 = 0;
    level = &D_80069E1C[D_8007B350.vars.unk4];
    DrawSync(0);
    BgColorReset();
    func_8004EE24();
    func_8001E5BC();
    func_8001ED60();
    func_80020A20();
    func_80028840(10);
    IrisOpenFromClosed();
    func_8001F660();
    func_8001FB68();
    func_8002AA78();
    func_80018984();
    func_8004B250();
    func_80026150();
    func_80026338();
    func_80027944(0x100);
    SetDispMask(0);
    FrameBeginSwapOt();
    func_8001ED9C(0x140, 0xF0, 0x10);
    rect.x = 0x140;
    rect.y = 0;
    rect.w = 0x2C0;
    rect.h = 0x200;
    ClearImage(&rect, 0, 0, 0xFF);
    rect.x = 0;
    rect.y = 0xF0;
    rect.w = 0x140;
    rect.h = 0x10;
    ClearImage(&rect, 0, 0, 0xFF);
    rect.y += 0x100;
    ClearImage(&rect, 0, 0, 0xFF);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x140;
    rect.h = 0x1FF;
    ClearImage(&rect, 0, 0, 0);
    PutDispEnv(&D_8007D2C0[0].disp);
    // Always false, but GCC 2.8.1 keeps the test (`addiu; beqz` in the ROM).
    if (level->unkC == NULL) {
        return 0;
    }
    offsets = func_8001CEE4(D_800688A0, NULL, 0);
    do {
        i = func_8001D1B4();
    } while (i == 0);
    if (i < 0) {
        return 0;
    }
    if (func_8001FB98(
            D_800688AC, offsets, level->unkC[D_8007B350.vars.unk64]) == 0) {
        return 0;
    }
    func_80025728(0x1F4);
    D_8007B350.vars.bgLayers[0].sheetIndex = 0x2F;
    D_8007B350.vars.bgLayers[0].flags = 0;
    D_8007B350.vars.bgLayers[0].type = 1;
    for (i = 0; i < 2; i++) {
        FrameBeginSwapOt();
        func_8001EB58();
        func_80025DF4();
        func_80050628();
        TiledLayerDraw(&D_8007B350.vars.bgLayers[0]);
        D_8007D2C0[0].draw.isbg = 1;
        D_8007D2C0[1].draw.isbg = 1;
        if (i == 1 && !(level->unk18 & 2)) {
            switch (D_8007B350.vars.unk4) {
            case 24:
                x = 0x28;
                y = 0x21;
                break;
            case 2:
                x = 0x9E;
                y = 0xC0;
                break;
            case 10:
                x = 0x8C;
                y = 0xB4;
                break;
            case 1:
            case 6:
                x = 0x96;
                y = 0xBE;
                break;
            case 9:
                x = 0x9B;
                y = 0xB9;
                break;
            default:
                x = 0x1C;
                y = 0xB4;
                break;
            }
            func_800150B0(x, y, 0x59, D_8007B350.vars.unk64 * 2);
            func_800150B0(x - 6, y - 6, 0x59, D_8007B350.vars.unk64 * 2 | 1);
        }
        func_80025CE8();
        DrawSync(0);
        g_FrameReadyToSubmit = 1;
        g_SubmitDrawEnv = g_CurDrawEnv;
        g_SubmitOt = &g_CurOt[0x3FF];
        VSync(2);
    }
    SetDispMask(1);
    if (level->unk18 & 2) {
        i = 1;
        do {
            if (level->unk18 & 8) {
                if (i >= 300) {
                    goto done;
                }
            } else if (level->unk18 & 2) {
                if (i >= 300) {
                    return 1;
                }
                if (i >= 150 && (D_8007C788[0].unk4 & 0x20000000)) {
                    goto done;
                }
            } else if (D_8007C788[0].unk4 & 0x400000) {
                return 1;
            }
            FrameBeginSwapOt();
            func_8001EB58();
            func_80025DF4();
            func_80050628();
            TiledLayerDraw(&D_8007B350.vars.bgLayers[0]);
            D_8007D2C0[0].draw.isbg = 1;
            D_8007D2C0[1].draw.isbg = 1;
            if (!(level->unk18 & 2) && !(i & 8)) {
                func_800150B0(0x21, 0xCB, 0x58, 0);
            }
            func_80025CE8();
            DrawSync(0);
            g_FrameReadyToSubmit = 1;
            g_SubmitDrawEnv = g_CurDrawEnv;
            g_SubmitOt = &g_CurOt[0x3FF];
            func_8001DF7C(0);
            func_8001DF7C(1);
            VSync(2);
        } while (i++ < 900);
    }
done:
    return 1;
}
