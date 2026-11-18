// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

CdlCB CdSyncCallback(CdlCB func) {
    CdlCB old = D_80075FEC;

    D_80075FEC = func;
    return old;
}
