// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// Removes every script of the object's list.
void func_8004B024(EntityData* data) {
    while (data->unk15C != NULL) {
        func_8004AFA8(data, data->unk15C);
    }
}
