// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padmain.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_800653AC(PadInfo* p) {
    s32 ret = D_800764B0[D_80076470++](p);

    if (ret >= 0) {
        if (D_80076470 != 0) {
            if (D_80076470 != 3 || *p->recv_buf != 0x80) {
                setRC2wait(0x3C);
                if (_padClrIntSio0() == 0) {
                    D_8007642C(-3);
                }
            }
        }
        if (D_80076470 >= 5) {
            D_80076470--;
        }
    } else {
        D_8007642C(ret);
    }
}
