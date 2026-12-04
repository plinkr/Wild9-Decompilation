// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from dcb_decomp src/main/psyq/libgpu_sys_2.c
// (MIT, (c) 2026 ReGame Labs), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

// Builds a GPU draw mode command (0xE1).
u32 func_8005B3A0(s32 dither, s32 draw_on_display, s32 tpage) {
    return (draw_on_display ? 0xE1000200 : 0xE1000000) | (dither ? 0x400 : 0) |
           (tpage & 0x9FF);
}
