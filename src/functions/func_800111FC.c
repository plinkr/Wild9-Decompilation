// SPDX-License-Identifier: AGPL-3.0-or-later
// https://decomp.me/scratch/Cx3h3

#include "types.h"
#include "functions.h"

// Interpolates the keys between the previous key (the last one whose frame
// has flag 0x1 at unkF clear) and this one, using the frame times at unk1C.
void func_800111FC(func_80019718_Key* key, func_80019718_Frame* frame) {
    func_80019718_Key* prev;
    func_80019718_Frame* prevFrame;
    func_80019718_Key* k;
    func_80019718_Frame* f;
    s32 duration;
    s32 t;
    s32 d0, d2, d4, d6, d8, dA, dE, d10, d12;
    s32 base;

    if (frame->unk1C == 0) {
        return;
    }
    prevFrame = frame - 1;
    if (frame->unkF & 1) {
        return;
    }
    prev = key - 1;
    while (prevFrame->unk1C != 0 && (prevFrame->unkF & 1)) {
        prev--;
        prevFrame--;
    }
    duration = frame->unk1C - prevFrame->unk1C;
    d0 = key->unk0 - prev->unk0;
    d2 = key->unk2 - prev->unk2;
    d4 = key->unk4 - prev->unk4;
    d6 = key->unk6 - prev->unk6;
    d8 = key->unk8 - prev->unk8;
    dA = key->unkA - prev->unkA;
    dE = key->unkE - prev->unkE;
    base = (prev->unk10 - prevFrame->unk8) & 0xFFF;
    d10 =
        ((((key->unk10 - frame->unk8) & 0xFFF) - base + 0x800) & 0xFFF) - 0x800;
    d12 = key->unk12 - prev->unk12;

    for (k = prev + 1, f = prevFrame + 1; k < key; k++, f++) {
        t = f->unk1C - prevFrame->unk1C;
        k->unk0 = prev->unk0 + d0 * t / duration;
        k->unk2 = prev->unk2 + d2 * t / duration;
        k->unk4 = prev->unk4 + d4 * t / duration;
        k->unk6 = prev->unk6 + d6 * t / duration;
        k->unk8 = prev->unk8 + d8 * t / duration;
        k->unkA = prev->unkA + dA * t / duration;
        k->unkE = prev->unkE + dE * t / duration;
        k->unk10 = (f->unk8 + (d10 * t / duration + base)) & 0xFFF;
        k->unk12 = prev->unk12 + d12 * t / duration;
    }
}
