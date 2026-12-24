// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/ds/dscb.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#ifndef WILD9_PSYQ_LIBDS_H
#define WILD9_PSYQ_LIBDS_H

#include "types.h"

typedef void (*DslCB)(u8, u8*);

// The callbacks DsSyncCallback, DsReadyCallback and DsStartCallback install.
typedef struct {
    DslCB sync;  /* 0x00 */
    DslCB ready; /* 0x04 */
    DslCB start; /* 0x08 */
} DslCallbacks;

#endif
