// SPDX-License-Identifier: AGPL-3.0-or-later

#include "decomp.h"
#include "globals.h"

void func_80033C3C(Entity* ent, u8 which, s16 value) {
    EntityData* data = ent->data;
    RotAxis* axis;

    switch (which) {
    case 1:
        axis = &data->props.rot[0];
        break;
    case 2:
        axis = &data->props.rot[1];
        break;
    case 4:
        axis = &data->props.rot[2];
        break;
    default:
        g_ErrorCount++;
        return;
    }
    axis->target = value;
    axis->angle = value;
    axis->flags &= ~1;
}
