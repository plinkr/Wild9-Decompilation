// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBDS DSCB.OBJ.
// Ported from psy-q-decomp src/ds/dscb.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "functions.h"
#include "psyq/libds.h"

// Not static: the PsyQ signatures list it as an external symbol.
DslCallbacks GlobalCallback;

DslCB DsSyncCallback(DslCB func) {
    DslCB old = GlobalCallback.sync;

    GlobalCallback.sync = func;
    return old;
}

DslCB DsReadyCallback(DslCB func) {
    DslCB old = GlobalCallback.ready;

    GlobalCallback.ready = func;
    return old;
}

DslCB DsStartCallback(DslCB func) {
    DslCB old = GlobalCallback.start;

    GlobalCallback.start = func;
    return old;
}

void* DsDataCallback(void* callback) { return DMACallback(3, callback); }
