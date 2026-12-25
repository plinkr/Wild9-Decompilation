// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSPU S_F.OBJ.
// Ported from psy-q-decomp src/spu/s_f.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

u32 SpuFlush(u32 ev) {
    s32 i;
    u32 done = 0;
    // Without this copy of `ev` the registers differ.
    u32 all = ev;

    if (((all == SPU_EVENT_ALL) || (all & SPU_EVENT_PITCHLFO)) &&
        (_spu_RQmask & SPU_EVENT_PITCHLFO)) {
        _spu_RQmask &= ~SPU_EVENT_PITCHLFO;
        done = SPU_EVENT_PITCHLFO;
        _spu_RXX->rxx.chan_fm[0] = _spu_RQ[4];
        _spu_RXX->rxx.chan_fm[1] = _spu_RQ[5];
    }

    if (((all == SPU_EVENT_ALL) || (ev & SPU_EVENT_NOISE)) &&
        (_spu_RQmask & SPU_EVENT_NOISE)) {
        _spu_RQmask &= ~SPU_EVENT_NOISE;
        done |= SPU_EVENT_NOISE;
        _spu_RXX->rxx.noise_mode[0] = _spu_RQ[6];
        _spu_RXX->rxx.noise_mode[1] = _spu_RQ[7];
    }

    if (((all == SPU_EVENT_ALL) || (ev & SPU_EVENT_REVERB)) &&
        (_spu_RQmask & SPU_EVENT_REVERB)) {
        _spu_RQmask &= ~SPU_EVENT_REVERB;
        done |= SPU_EVENT_REVERB;
        _spu_RXX->rxx.rev_mode[0] = _spu_RQ[8];
        _spu_RXX->rxx.rev_mode[1] = _spu_RQ[9];
    }

    if (((all == SPU_EVENT_ALL) || (ev & SPU_EVENT_KEY)) &&
        (_spu_RQmask & SPU_EVENT_KEY)) {
        _spu_RQmask &= ~SPU_EVENT_KEY;
        _spu_RXX->rxx.key_on[0] = _spu_RQ[0];
        _spu_RXX->rxx.key_on[1] = _spu_RQ[1];
        _spu_RXX->rxx.key_off[0] = _spu_RQ[2];
        _spu_RXX->rxx.key_off[1] = _spu_RQ[3];

        for (i = 0; i < 4; i++) {
            _spu_RQ[i] = 0;
        }

        done |= SPU_EVENT_KEY;

        if (_spu_env & SPU_ENV_EVENT_QUEUEING) {
            _spu_keystat = _spu_RQvoice;
        }
    }

    return done;
}
