// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSPU S_INI.OBJ.
// The functions: Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libspu_s_ini_1.c and libspu_s_ini_2.c (MIT, (c) 2026
// Bash Alarmist). The data: Ported from psy-q-decomp src/spu/s_ini.c (MIT,
// (c) 2024 the psy-q-decomp contributors). Both derive from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

// The version record of the library ("Ps", library 0x11, 4.2), which nothing
// reads: __ps_libinfo__ in psy-q-decomp.
static s32 D_80075DE8[2] = {0x21117350, 0x004247AD};

s32 _spu_EVdma = 0;
u32 _spu_keystat = 0;
s32 _spu_trans_mode = 0;
s32 _spu_rev_flag = 0;
s32 _spu_rev_reserve_wa = 0;
s32 _spu_rev_offsetaddr = 0;
SpuReverbAttr _spu_rev_attr = {0, 0, {0, 0}, 0, 0};
volatile s32 _spu_RQvoice = 0;
volatile s32 _spu_RQmask = 0;
u16 _spu_voice_centerNote[24] = {
    0xC000, 0xC000, 0xC000, 0xC000, 0xC000, 0xC000, 0xC000, 0xC000,
    0xC000, 0xC000, 0xC000, 0xC000, 0xC000, 0xC000, 0xC000, 0xC000,
    0xC000, 0xC000, 0xC000, 0xC000, 0xC000, 0xC000, 0xC000, 0xC000,
};
s32 _spu_env = 0;
s32 _spu_isCalled = 0;

void _SpuInit(s32 bHot) {
    s32 i;

    ResetCallback();
    _spu_init(bHot);
    if (!bHot) {
        for (i = 0; i < 24; i++) {
            _spu_voice_centerNote[i] = 0xC000;
        }
    }
    SpuStart();
    _spu_rev_flag = 0;
    _spu_rev_reserve_wa = 0;
    _spu_rev_attr.mode = 0;
    _spu_rev_attr.depth.left = 0;
    _spu_rev_attr.depth.right = 0;
    _spu_rev_attr.delay = 0;
    _spu_rev_attr.feedback = 0;
    _spu_rev_offsetaddr = _spu_rev_startaddr[0];
    _spu_FsetRXX(SPU_RXX_REV_WA_START_ADDR, _spu_rev_offsetaddr, 0);
    _spu_AllocBlockNum = 0;
    _spu_AllocLastNum = 0;
    _spu_memList = NULL;
    _spu_trans_mode = 0;
    _spu_transMode = 0;
    _spu_keystat = 0;
    _spu_RQmask = 0;
    _spu_RQvoice = 0;
    _spu_env = 0;
}

void SpuStart(void) {
    if (!_spu_isCalled) {
        _spu_isCalled = 1;
        EnterCriticalSection();
        _SpuDataCallback(_spu_FiDMA);
        _spu_EVdma = OpenEvent(HwSPU, EvSpCOMP, EvMdNOINTR, NULL);
        EnableEvent(_spu_EVdma);
        ExitCriticalSection();
    }
}
