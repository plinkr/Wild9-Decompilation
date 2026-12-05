// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Takes only the two quantization tables from `env`: the DCT table sent after
 * them (func_80067BB8) stays the library's own.
 */
s32* DecDCTPutEnv(s32* env) {
    s32* src;
    s32* dst;
    s32 i;

    src = env;
    dst = &D_800764D4[1];
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = &D_800764D4[17];
    src = env + 16;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    func_80067BB8(D_800764D4, 0x20);
    func_80067BB8(D_80076558, 0x20);
    return env;
}
