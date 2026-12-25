// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSPU S_ITC.OBJ.
// Ported from psy-q-decomp src/spu/s_itc.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 SpuIsTransferCompleted(s32 flag) {
    s32 ev;

    if ((_spu_trans_mode == SPU_TRANSFER_BY_IO) || (_spu_inTransfer == 1)) {
        return 1;
    }

    ev = TestEvent(_spu_EVdma);
    if (flag == SPU_TRANSFER_WAIT) {
        while (ev == 0) {
            ev = TestEvent(_spu_EVdma);
        }
        _spu_inTransfer = 1;
        return 1;
    }

    if (ev == 1) {
        _spu_inTransfer = 1;
    }
    return ev;
}
