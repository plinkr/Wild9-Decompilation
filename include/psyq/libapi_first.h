// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/api/gnu/first.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#ifndef WILD9_PSYQ_LIBAPI_FIRST_H
#define WILD9_PSYQ_LIBAPI_FIRST_H

#include "types.h"
#include "functions.h"
#include "globals.h"

#define DEVICE_TABLE (*(DeviceTable**)0x150)
#define DEVICE_TABLE_SIZE (*(u32*)0x154)

// FIRST.OBJ inlines these two lookups of the BIOS device table into
// firstfile and func_800575B0.
static inline s32 save_firstfile(char* name) {
    DeviceTable* d;
    DeviceTable* tbl = DEVICE_TABLE;
    s32 n = DEVICE_TABLE_SIZE / sizeof(DeviceTable);

    for (d = tbl; d < tbl + n; d++) {
        if (d->dt_string != 0 && strcmp(d->dt_string, name) == 0) {
            D_800784B0 = d->dt_firstfile;
            return 1;
        }
    }
    return 0;
}

static inline void set_firstfile(char* name, FirstFileFunc func) {
    DeviceTable* d;
    DeviceTable* tbl = DEVICE_TABLE;
    s32 n = DEVICE_TABLE_SIZE / sizeof(DeviceTable);

    for (d = tbl; d < tbl + n; d++) {
        if (d->dt_string != 0 && strcmp(d->dt_string, name) == 0) {
            d->dt_firstfile = func;
            return;
        }
    }
}

#endif
