// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBC2 CTYPE.OBJ.

#include "types.h"
#include "functions.h" // IWYU pragma: keep
#include "psyq/ctype.h"

//! @bug The table ends at 0x7F. The two functions below and _putchar also read
//! it for characters from 0x80 on, and get the class from the data that
//! follows.
s8 _ctype_[] = {
    0,                                                                 // EOF
    _C,      _C,      _C,      _C,      _C,      _C,      _C,      _C, // 0x00
    _C,      _S,      _S,      _S,      _S,      _S,      _C,      _C, // 0x08
    _C,      _C,      _C,      _C,      _C,      _C,      _C,      _C, // 0x10
    _C,      _C,      _C,      _C,      _C,      _C,      _C,      _C, // 0x18
    _S | _P, _P,      _P,      _P,      _P,      _P,      _P,      _P, // 0x20
    _P,      _P,      _P,      _P,      _P,      _P,      _P,      _P, // 0x28
    _N,      _N,      _N,      _N,      _N,      _N,      _N,      _N, // 0x30
    _N,      _N,      _P,      _P,      _P,      _P,      _P,      _P, // 0x38
    _P,      _U | _X, _U | _X, _U | _X, _U | _X, _U | _X, _U | _X, _U, // 0x40
    _U,      _U,      _U,      _U,      _U,      _U,      _U,      _U, // 0x48
    _U,      _U,      _U,      _U,      _U,      _U,      _U,      _U, // 0x50
    _U,      _U,      _U,      _P,      _P,      _P,      _P,      _P, // 0x58
    _P,      _L | _X, _L | _X, _L | _X, _L | _X, _L | _X, _L | _X, _L, // 0x60
    _L,      _L,      _L,      _L,      _L,      _L,      _L,      _L, // 0x68
    _L,      _L,      _L,      _L,      _L,      _L,      _L,      _L, // 0x70
    _L,      _L,      _L,      _P,      _P,      _P,      _P,      _C, // 0x78
};

s8 toupper(s8 c) {
    if ((_ctype_ + 1)[(u8)c] & _L) {
        c -= 0x20;
    }
    return c;
}

s8 tolower(s8 c) {
    if ((_ctype_ + 1)[(u8)c] & _U) {
        c += 0x20;
    }
    return c;
}
