// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Lists the files of the memory card directory `name` into `dir`; returns
// how many there are.
s32 func_8005663C(char* name, DIRENTRY* dir) {
    char path[128];
    s32 count;

    strcpy(path, name);
    strcat(path, D_800776CC);
    count = 0;
    if (firstfile(path, dir) == dir) {
        do {
            count++;
            dir++;
        } while (nextfile(dir) == dir);
    }
    return count;
}
