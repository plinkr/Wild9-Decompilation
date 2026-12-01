// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

s32 func_800335B0(Entity* ent, s32 arg1, s32 arg2) {
    EntityData* data;

    data = ent->data;
    if ((data->unk2CC.unkC == arg1) &&
        ((arg2 < 0) || (data->unk2CC.unkE == arg2))) {
        return 1;
    }
    return 0;
}
