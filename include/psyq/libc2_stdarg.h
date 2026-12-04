// SPDX-License-Identifier: AGPL-3.0-or-later
// PsyQ's argument list walking: the caller's spilled argument registers as a
// plain `char*` list (LIBC2's prnt and sprintf, LIBSPU's _spu_t).

#ifndef WILD9_PSYQ_LIBC2_STDARG_H
#define WILD9_PSYQ_LIBC2_STDARG_H

#define va_rounded_size(type)                                                  \
    ((sizeof(type) + sizeof(int) - 1) & ~(sizeof(int) - 1))

#define va_start(ap, last) ((ap) = (char*)&(last) + va_rounded_size(last))

// Each argument takes a word; a narrower one is read from its low end.
#define va_arg(ap, type)                                                       \
    (*(type*)(((ap) += va_rounded_size(type)) - va_rounded_size(type)))

#endif
