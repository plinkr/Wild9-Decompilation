// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Starts the MDEC output DMA of `size` words into `dst`, in 32-word blocks,
 * after func_80067D68 waits for the output side.
 */
void func_80067C48(u32* dst, u32 size) {
    func_80067D68();

    *D_8007661C |= 0x88;
    *D_800765F8 = 0;
    *D_800765F0 = (s32)dst;
    *D_800765F4 = ((size >> 5) << 16) | 0x20;
    *D_800765F8 = 0x01000200;
}
