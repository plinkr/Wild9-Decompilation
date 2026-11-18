// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

CdlCB CdReadCallback(CdlCB func) {
    CdlCB old = D_80076314;

    D_80076314 = func;
    return old;
}
