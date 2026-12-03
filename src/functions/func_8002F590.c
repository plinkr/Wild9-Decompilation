// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8002F590(Entity* ent) {
    func_8002EF38_Point points[12];
    EntityData* data = ent->data;

    func_8002EF38(&data->unkF8, ent, data, points);
    func_8002F384(points);
}
