// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8002F590(Entity* ent) {
    u8 buffer[0x60];
    EntityData* data = ent->data;

    func_8002EF38(&data->unkF8, ent, data, buffer);
    func_8002F384(buffer);
}
