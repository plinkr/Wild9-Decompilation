// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBAPI FIRST.OBJ.
// Ported from psy-q-decomp src/api/gnu/first.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "psyq/libapi.h"

#define DEVICE_TABLE (*(DeviceTable**)0x150)
#define DEVICE_TABLE_SIZE (*(u32*)0x154)

static s32 _firstfile(s32* flags, s32 arg1, s32 arg2);

static FirstFileFunc s_FirstFileHandler;
static char s_DeviceName[32];

static inline s32 save_firstfile(char* name) {
    DeviceTable* d;
    DeviceTable* tbl = DEVICE_TABLE;
    s32 n = DEVICE_TABLE_SIZE / sizeof(*tbl);

    for (d = tbl; d < tbl + n; d++) {
        if (d->dt_string && !strcmp(d->dt_string, name)) {
            s_FirstFileHandler = d->dt_firstfile;
            return 1;
        }
    }
    return 0;
}

static inline void set_firstfile(char* name, FirstFileFunc func) {
    DeviceTable* d;
    DeviceTable* tbl = DEVICE_TABLE;
    s32 n = DEVICE_TABLE_SIZE / sizeof(*tbl);

    for (d = tbl; d < tbl + n; d++) {
        if (d->dt_string && !strcmp(d->dt_string, name)) {
            d->dt_firstfile = func;
            return;
        }
    }
}

/**
 * Returns 0 when the device of `name` is not in the BIOS device table.
 * _firstfile replaces the device's firstfile handler until the BIOS calls
 * it.
 */
DIRENTRY* firstfile(char* name, DIRENTRY* dir) {
    char* s = name;
    char* p = s_DeviceName;

    // Stops at the unit number or the colon: "bu00:*" gives "bu".
    //! @bug The length is not checked: 32 or more leading characters from ';'
    //! up write past s_DeviceName.
    while (*s >= ';') {
        *p++ = *s++;
    }
    *p = 0;

    if (!save_firstfile(s_DeviceName)) {
        return 0;
    }
    //! @bug If firstfile2 returns without calling _firstfile, it stays
    //! installed: the next call saves it as the device's own handler, and it
    //! then calls itself without end.
    set_firstfile(s_DeviceName, _firstfile);
    return firstfile2(name, dir);
}

/**
 * The firstfile handler firstfile installs: restores the device's own handler
 * and calls it, after setting the flags of the file's I/O block to 1 if they
 * are 0.
 */
static s32 _firstfile(s32* flags, s32 arg1, s32 arg2) {
    if (*flags == 0) {
        *flags = 1;
    }
    set_firstfile(s_DeviceName, s_FirstFileHandler);
    return s_FirstFileHandler(flags, arg1, arg2);
}
