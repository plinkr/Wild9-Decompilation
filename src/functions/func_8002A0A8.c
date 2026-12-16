// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

// Adds `amount` to props.hitPoints. Returns -1 when flag 0x2000 blocks it, 1
// while the result stays positive, else 0 after clamping it to 0.
s32 func_8002A0A8(EntityData* data, s32 amount) {
    if (data->classId == 2 && amount < 0 && D_8007B350.vars.unk24 == 0) {
        amount >>= 1;
    }
    if (!(data->props.flags & 0x2000)) {
        data->props.hitPoints += amount;
        if (data->props.hitPoints <= 0) {
            data->props.hitPoints = 0;
            if (data->classId != 2) {
                data->unk4.half[0] |= 1;
            }
            return 0;
        }
        return 1;
    }
    return -1;
}
