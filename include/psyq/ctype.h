// SPDX-License-Identifier: AGPL-3.0-or-later
// The character classes of LIBC2's table (CTYPE.OBJ), with the names and values
// of BSD's ctype.h, which fit the table.

#ifndef WILD9_PSYQ_CTYPE_H
#define WILD9_PSYQ_CTYPE_H

#include "types.h"

#define _U 0x01 // upper case
#define _L 0x02 // lower case
#define _N 0x04 // digit
#define _S 0x08 // space
#define _P 0x10 // punctuation
#define _C 0x20 // control
#define _X 0x40 // hexadecimal letter
#define _B 0x80 // blank; no entry of the table has it

// One entry per character from EOF (-1): the class of c is in entry c + 1.
extern s8 _ctype_[];

#endif
