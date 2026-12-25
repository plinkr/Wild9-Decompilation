// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSPU S_W.OBJ.
// Ported from psy-q-decomp src/spu/s_w.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

u32 SpuWrite(u8* addr, u32 size) {
    if (size > 0x7EFF0) {
        size = 0x7EFF0;
    }
    _spu_Fw(addr, size);
    if (_spu_transferCallback == NULL) {
        _spu_inTransfer = 0;
    }
    return size;
}
