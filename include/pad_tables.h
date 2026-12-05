// SPDX-License-Identifier: AGPL-3.0-or-later

// The per port tables of the pad module (func_8001D8DC to func_8001DF7C).
// The module defined them `static`: they lie in .sbss, and func_8001DE60
// reaches their second elements through $gp, which ASPSX does only for a
// symbol its module defines.

#ifndef WILD9_PAD_TABLES_H
#define WILD9_PAD_TABLES_H

#include "types.h"
#include "globals.h"

static u8 D_800776E8[2];
static s32 D_800776F0[2];
static u8 D_800776F8[2][2];
static s32 D_80077700[2];
static s32 D_80077708[2];

// The bodies of func_8001D96C and func_8001D9B8, as func_8001D8DC has them
// inlined. The u8 parameter is the `andi 0xFF` func_8001D8DC applies to its
// s32 arguments.
static inline void func_8001D96C_inline(s32 port, u8 value) {
    if ((D_8007B350.vars.unk2C != 0 && D_8007754C != 6) || value == 0) {
        D_80077708[port] = value;
    }
}

static inline void func_8001D9B8_inline(s32 port, u8 value) {
    if ((D_8007B350.vars.unk2C != 0 && D_8007754C != 6) || value == 0) {
        D_800776F8[port][1] = value;
    }
}

#endif
