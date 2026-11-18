// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from dcb_decomp src/main/psyq/libc2_printf.c
// (MIT, (c) 2026 ReGame Labs), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

// !FAKE: callers see printf as variadic, but the ROM body spills the
// argument registers after the prologue, as a fixed four-argument function.
s32 printf_args(char* fmt, s32 arg1, s32 arg2, s32 arg3) __asm__("printf");

/**
 * Prints `fmt` to the console, passing prnt the address of the argument
 * registers spilled to their home slots as the argument list.
 */
s32 printf_args(char* fmt, s32 arg1, s32 arg2, s32 arg3) {
    char** fmtp = &fmt;
    s32* args = &arg1;

    args[1] = arg2;
    args[2] = arg3;
    return prnt(1, *fmtp, (char*)args);
}
