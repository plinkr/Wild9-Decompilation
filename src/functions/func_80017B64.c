// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_80017B64(Entity* ent) {
    EntityData* data;

    data = ent->data;
    if (data->unk190.unk0 & 0x80) {
        func_80017580(data);
        return;
    }
    func_800172A4(data);
}
