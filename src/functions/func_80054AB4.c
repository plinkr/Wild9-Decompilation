// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "heap.h"

// Draws one digit of the count (its two sprite halves). Written out in the
// caller instead of inlined, GCC swaps the tens and digit registers.
static inline void* func_80054AB4_digit(s32 x, s32 digit, void* p) {
    p = func_80054978(x, 0xD7, 0x72, digit * 2 + 30, p);
    return func_80054978(x, 0xD7, 0x72, digit * 2 + 31, p);
}

// Draws the sprites of sheet 114 for the script step D_8007778C and the
// two-digit count of D_8007B350.vars.unk8.
void func_80054AB4(Entity* ent) {
    u8* node;
    void* p;
    s32 count;
    s32 tens;

    node = HeapAllocTop(0x7D0);
    if (node == NULL) {
        return;
    }
    p = node + 0x7D0;
    switch (D_8007778C) {
    case 1:
        if (D_8007B350.vars.unk8 == 0) {
            p = func_80054978(
                0xE3, 0x41, 0x72, (D_8007B350.vars.language + 10) * 2, p);
            p = func_80054978(
                0xE3, 0x41, 0x72, (D_8007B350.vars.language + 10) * 2 + 1, p);
        } else {
            p = func_80054978(
                0xE5, 0x3F, 0x72, (D_8007B350.vars.language + 5) * 2, p);
            p = func_80054978(
                0xE5, 0x3F, 0x72, (D_8007B350.vars.language + 5) * 2 + 1, p);
            p = func_80054978(0xE0, 0x65, 0x72, D_800778A4 / 30 * 2 + 30, p);
            p = func_80054978(0xE0, 0x65, 0x72, D_800778A4 / 30 * 2 + 31, p);
        }
        break;
    case 2:
        p = func_80054978(0xE1, 0x3C, 0x72, D_8007B350.vars.language * 2, p);
        p = func_80054978(
            0xE1, 0x3C, 0x72, D_8007B350.vars.language * 2 + 1, p);
        break;
    }
    p = func_80054978(0x2E, 0xD6, 0x72, 0x34, p);
    p = func_80054978(0x2E, 0xD6, 0x72, 0x35, p);
    p = func_80054978(0x54, 0xD8, 0x72, 0x36, p);
    p = func_80054978(0x54, 0xD8, 0x72, 0x37, p);
    count = D_8007B350.vars.unk8;
    if (count < 0) {
        count = 0;
    }
    if (count >= 100) {
        count = 99;
    }
    if (count >= 10) {
        tens = count / 10;
        p = func_80054AB4_digit(0x6E, tens, p);
        p = func_80054AB4_digit(0x7D, count - tens * 10, p);
    } else {
        p = func_80054AB4_digit(0x6E, count, p);
    }
    if (p == node + 0x7D0) {
        HeapFree(node);
        return;
    }
    HeapFreeDeferred(HeapShrinkFront(node, p));
}
