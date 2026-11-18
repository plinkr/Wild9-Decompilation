// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

CdlCB CdReadyCallback(CdlCB func) {
    CdlCB old = D_80075FF0;

    D_80075FF0 = func;
    return old;
}
