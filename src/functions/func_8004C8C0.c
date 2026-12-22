// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8004C8C0(Entity* ent) {
    EntityData* data;

    data = ent->data;
    func_8004C8F0(data->beamTrail, data->mainThread.regs[11]);
}
