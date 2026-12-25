// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSPU S_STM.OBJ.
// Ported from psy-q-decomp src/spu/s_stm.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 SpuSetTransferMode(s32 mode) {
    s32 io;

    // Neither `io = mode == 1` nor an if chain gives the original branches.
    switch (mode) {
    case SPU_TRANSFER_BY_DMA:
        io = 0;
        break;
    case SPU_TRANSFER_BY_IO:
        io = 1;
        break;
    default:
        io = 0;
        break;
    }

    _spu_trans_mode = mode;
    _spu_transMode = io;
    return io;
}
