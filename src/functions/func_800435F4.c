// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_800435F4(ScriptCtx* ctx) {
    Entity* ent;
    EntityData* data;
    s32 index;

    ent = ctx->unk44;
    data = ent->data;
    index = data->unk160[0];
    if (D_80077848[index] == 0 || D_80077924 > 0) {
        data->flags.half[0] |= ENTITY_REMOVE;
        D_800777C4--;
    }
    if (data->pathState.z > 0x1838000) {
        func_8003C174(ent, -1, 2);
    } else {
        func_8003C174(ent, 2, -1);
    }
    data->pathState.x = (D_8007792C[index].vx << 12) +
                        (D_8006FE08[D_80077AC0[index]] >> 16) * 400;
    data->pathState.y = D_8007792C[index].vy << 12;
    data->pathState.z =
        (D_8007792C[index].vz << 12) +
        (D_8006FE08[(D_80077AC0[index] + 0x400) & 0xFFF] >> 16) * 400;
    data->props.rot[1].angle = D_80077AC0[index] + 0x400;
    D_80077AC0[index] = (D_80077AC0[index] - 0x20) & 0xFFF;
}
