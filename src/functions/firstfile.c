// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/api/gnu/first.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "functions.h"
#include "globals.h"
#include "psyq/libapi_first.h"

/**
 * Finds the first file matching `name`, or returns 0 when its device is not
 * in the BIOS device table. Until the BIOS calls it, func_800575B0 replaces
 * the device's firstfile handler.
 */
DIRENTRY* firstfile(char* name, DIRENTRY* dir) {
    char* s;
    char* p;

    s = name;
    p = D_800784B8;
    while (*s >= ';') {
        *p++ = *s++;
    }
    *p = 0;

    if (!save_firstfile(D_800784B8)) {
        return 0;
    }
    set_firstfile(D_800784B8, func_800575B0);
    return firstfile2(name, dir);
}
