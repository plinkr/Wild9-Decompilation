// SPDX-License-Identifier: AGPL-3.0-or-later
// https://decomp.me/scratch/axmWc

#include "types.h"
#include "decomp.h"

#define ADDR_MASK 0xFFFFFF

void func_800101D8(s32* base, s32 count) {
    s32 i;
    s32* current;
    s32* run_start;

    i = 0;
    current = base + count - 1;
    run_start = NULL;

    if (count > 0) {
        do {
            if (*current == (((s32)current - 4) & ADDR_MASK)) {
                if (run_start == NULL) {
                    run_start = current;
                }
            } else if (run_start != NULL) {
                *run_start = (s32)current & ADDR_MASK;
                run_start = NULL;
            }

            i++;
            current--;
        } while (i < count);
    }

    if (run_start != NULL) {
        *run_start = ADDR_MASK;
    }
}
