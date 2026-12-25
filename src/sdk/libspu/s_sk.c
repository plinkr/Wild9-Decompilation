// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSPU S_SK.OBJ.
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libspu_s_sk.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

//! @bug The queue keeps only the voices of the last call: a second key on (or
//! off) before SpuFlush replaces the first, but _spu_RQvoice, which becomes
//! _spu_keystat, counts both. Not reached: nothing sets bit 0 of _spu_env.
void SpuSetKey(s32 on_off, u32 voice_bit) {
    u32 lo = voice_bit & 0xFFFFFF;
    u32 hi = lo >> 16;

    switch (on_off) {
    case SPU_ON:
        if (_spu_env & SPU_ENV_EVENT_QUEUEING) {
            _spu_RQ[0] = lo;
            _spu_RQ[1] = hi;
            _spu_RQmask |= SPU_EVENT_KEY;
            _spu_RQvoice |= lo;
            if (_spu_RQ[2] & lo) {
                _spu_RQ[2] &= ~lo;
            }
            if (_spu_RQ[3] & hi) {
                _spu_RQ[3] &= ~hi;
            }
        } else {
            _spu_RXX->rxx.key_on[0] = lo;
            _spu_RXX->rxx.key_on[1] = hi;
            _spu_keystat |= lo;
        }
        break;
    case SPU_OFF:
        if (_spu_env & SPU_ENV_EVENT_QUEUEING) {
            _spu_RQ[2] = lo;
            _spu_RQ[3] = hi;
            _spu_RQmask |= SPU_EVENT_KEY;
            _spu_RQvoice &= ~lo;
            if (_spu_RQ[0] & lo) {
                _spu_RQ[0] &= ~lo;
            }
            if (_spu_RQ[1] & hi) {
                _spu_RQ[1] &= ~hi;
            }
        } else {
            _spu_RXX->rxx.key_off[0] = lo;
            _spu_RXX->rxx.key_off[1] = hi;
            _spu_keystat &= ~lo;
        }
        break;
    }
}
