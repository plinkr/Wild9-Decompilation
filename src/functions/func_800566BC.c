// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// Reads block 0 of the memory card in `chan`: returns the event that ended
// the read when it failed, 4 when the block lacks the "MC" mark, else 0.
s32 func_800566BC(s32 chan) {
    u8 buf[128];
    s32 result;

    memset((s8*)buf, 0, sizeof(buf));
    func_80055538();
    _new_card();
    _card_read(chan, 0, buf);
    result = func_800554C8();
    if (result != 0) {
        return result;
    }
    if (buf[0] != 'M' || buf[1] != 'C') {
        return 4;
    }
    return 0;
}
