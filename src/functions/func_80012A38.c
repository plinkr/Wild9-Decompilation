// SPDX-License-Identifier: AGPL-3.0-or-later
// https://decomp.me/scratch/hjdaU
// Draws the debug information overlay.

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_80012A38(void) {
    s32 entry0;
    s32 entry1;
    s32 entry2;
    u8* buffer;
    u32 stat1;
    u32 stat0;
    // !FAKE: without the pin GCC merges renderBuffer with buffer (s3); the
    // original reloads D_8007C7A8 into $s0 after each branch.
    register u8* renderBuffer asm("s0");
    s32 row = 0xA;
    s32 y;
    EntityData* data;
    func_80019718_Frame* frame;
    u8* callBuffer;
    u8* callFormat;

    stat0 = func_8001EC9C();
    stat1 = (u32)func_8001ED3C() >> 10;
    sprintf(
        buffer = D_8007C7A8, D_80068718, stat0 >> 10, stat1, func_8001ED54());
    buffer = D_8007C7A8;
    func_80025F44(buffer, row, row, 2);
    sprintf(buffer, D_80068738, (D_80077B7C * 0x64 + 0x80) >> 9, D_80077B7C);
    func_80025F44(buffer, row, 0x19, 2);
    sprintf(buffer, D_80068758, D_800777AC / 320, D_800777AC, D_80077B9C);
    func_80025F44(buffer, row, 0x23, 2);
    sprintf(buffer, D_8006877C, D_8007783C);
    func_80025F44(buffer, row, 0x32, 2);
    sprintf(buffer, D_80068794, D_80077818);
    func_80025F44(buffer, row, 0x3C, 2);
    sprintf(buffer, D_800687AC, D_8007784C, D_800778AC);
    func_80025F44(buffer, row, 0x50, 2);
    sprintf(buffer, D_800687C8, D_80077B30);
    func_80025F44(buffer, row, 0x64, 2);
    sprintf(buffer, D_800687E4, D_80077B64);
    func_80025F44(buffer, row, 0x6E, 2);
    sprintf(buffer, D_80068800, D_80077830, D_80077BF4, D_800777EC);
    func_80025F44(buffer, row, 0x7D, 2);
    sprintf(buffer, D_80068820, D_8007794C, 0x24,
            ((u32)D_8007794C * 0x24 + 0x3FF) >> 10);
    func_80025F44(buffer, row, 0x87, 2);
    sprintf(buffer, D_80068840, D_80077814);
    func_80025F44(buffer, row, 0x91, 2);

    {
        func_80019718_Anim* anim;
        s32 index;
        if (D_80077938 != NULL) {
            data = D_80077938->data;
            anim = data->unk2CC.unk4;
            if (anim != NULL) {
                y = 0xA0;
                index = data->unk2CC.unkE;
                frame = &anim->unk4[index];

                callBuffer = buffer;
                callFormat = D_800774CC;
                if (frame->unk1 < 0xC) {
                    entry0 = D_80069D94[frame->unk1];
                } else {
                    entry0 = D_80069DC0[0];
                }
                sprintf(callBuffer, callFormat, entry0);
                renderBuffer = D_8007C7A8;
                func_80025F44(renderBuffer, row, y, 0);
                y += 0xA;

                callBuffer = renderBuffer;
                callFormat = D_800774CC;
                if (frame->unk2[0] < 3) {
                    entry1 = D_80069DC4[frame->unk2[0]];
                } else {
                    entry1 = D_80069DD0[0];
                }
                sprintf(callBuffer, callFormat, entry1);
                renderBuffer = D_8007C7A8;
                func_80025F44(renderBuffer, row, y, 0);
                y += 0xA;

                callBuffer = renderBuffer;
                callFormat = D_800774CC;
                if (frame->unk2[1] < 3) {
                    entry2 = D_80069DC4[frame->unk2[1]];
                } else {
                    entry2 = D_80069DD0[0];
                }
                sprintf(callBuffer, callFormat, entry2);
                renderBuffer = D_8007C7A8;
                func_80025F44(renderBuffer, row, y, 0);
                y += 0xF;

                func_80025F44(D_80068858, row, y, 2);
                y += 0xA;
                sprintf(renderBuffer, D_800774D0, D_8007748C->unk4->unk2);
                func_80025F44(renderBuffer, row + 0x28, y, 0);
                sprintf(renderBuffer, D_800774D0, data->unk2CC.unkE);
                func_80025F44(renderBuffer, row + 0x58, y, 0);
                sprintf(renderBuffer, D_800774D0, data->unk2CC.unk10);
                func_80025F44(renderBuffer, row | 0x90, y, 0);
                sprintf(renderBuffer, D_800774D4, data->unk2CC.unk30 >> 12);
                func_80025F44(renderBuffer, row + 0xB8, y, 0);
            }
        }
    }
}
