// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "func_8002211C_tables.h"

void func_8002211C(void) {
    s16 angle[3];
    s32 i;
    s32 amp;
    s32* tab;

    angle[1] = (D_80077598[1] + D_800775A0[1]) & 0xFFF;
    if (D_80077598[1] > 0x800 && angle[1] < 0x800) {
        D_800775AA = func_8001F820(0x40, 0x80);
    }
    // `i` also holds D_80077598[2]: a separate local misses by 26 lines.
    i = (u16)D_80077598[2];
    // !FAKE: a do-while (0) statement macro in the original? Its LOOP_END note
    // is a full sched barrier that keeps the table base below this store.
    do {
        angle[2] = D_80077598[2] + D_800775A0[2];
    } while (0);
    tab = D_8006FE08;
    amp = D_800775AA;
    D_8007D400[1] = ((tab[D_80077598[1] & 0xFFF] >> 16) * amp) >> 12;
    D_80077B38->unk8 = func_80024300(tab[i & 0xFFF] >> 16, 0x71, 12);
    for (i = 0; i < 3; i++) {
        D_80077598[i] = angle[i] & 0xFFF;
    }
}
