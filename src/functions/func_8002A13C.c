// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

// Nearest-object search by list `arg1` and type `arg2`: a negative value
// means that argument is not used.
Entity* func_8002A13C(Entity* arg0, s32 arg1, s32 arg2, s32 arg3) {
    Entity* found;

    if (arg1 < 0) {
        found = func_8002A18C(arg0, arg2, arg3);
    } else if (arg2 >= 0) {
        found = func_8002A5A4(arg0, arg1, arg2, arg3);
    } else {
        found = func_8002A2F4(arg0, arg1);
    }
    return found;
}
