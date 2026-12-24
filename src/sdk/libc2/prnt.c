// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBC2 PRNT.OBJ. Its string literals and its jump table replace the labels
// D_800691F8, D_8006920C, D_80069214 and jtbl_80069228
// (config/unit_labels.txt).
// Ported from dcb_decomp src/main/psyq/libc2_prnt.c
// (MIT, (c) 2026 ReGame Labs), derived from Sony's PsyQ libraries.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "psyq/ctype.h"
#include "psyq/stdarg.h" // IWYU pragma: keep

#define LONGINT 0x01
#define LONGDBL 0x02
#define SHORTINT 0x04
#define ALT 0x08
#define LADJUST 0x10
#define ZEROPAD 0x20
#define HEXPREFIX 0x40

#define BUF 40

#define isascii(c) ((u32)(c) < 0x80)
#define isdigit(c) ((_ctype_ + 1)[(u8)(c)] & _N)
#define todigit(c) ((c) - '0')

//! @bug `%hu`, `%ho` and `%hx` sign extend their argument: 0xFFFF prints as a
//! 32 bit value.
#define ARG()                                                                  \
    _ulong = flags & LONGINT    ? va_arg(argp, s32)                            \
             : flags & SHORTINT ? va_arg(argp, s16)                            \
                                : va_arg(argp, s32);

s32 prnt(s32 fd, char* fmt0, char* argp) {
    u8* fmt;
    s32 ch;
    s32 cnt;
    s32 n;
    char* t;
    u32 _ulong;
    s32 base;
    s32 dprec;
    s32 fieldsz;
    s32 flags;
    s32 fpprec;
    s32 prec;
    s32 realsz;
    s32 size;
    s32 width;
    char sign;
    char* digs;
    char buf[BUF];

    if (fmt0 == NULL) {
        return 0;
    }
    fmt = fmt0;
    digs = "0123456789abcdef";
    for (cnt = 0;; ++fmt) {
        if ((ch = *fmt) == 0) {
            _putchar_flash();
            return cnt;
        }
        if (ch != '%') {
            //! @bug Literal characters are not counted: the return value and
            //! `%n` cover only the conversions.
            // PRNT.OBJ calls _putchar unprototyped: ch is passed as an int.
            ((void (*)(s32))_putchar)(ch);
            continue;
        }
        flags = 0;
        dprec = 0;
        fpprec = 0;
        width = 0;
        prec = -1;
        sign = '\0';

    rflag:
        switch (*++fmt) {
        case ' ':
            if (!sign) {
                sign = ' ';
            }
            goto rflag;

        case '#':
            flags |= ALT;
            goto rflag;

        case '*':
            if ((width = va_arg(argp, s32)) >= 0) {
                goto rflag;
            }
            width = -width;
        case '-':
            flags |= LADJUST;
            goto rflag;

        case '+':
            sign = '+';
            goto rflag;

        case '.':
            if (*++fmt == '*') {
                n = va_arg(argp, s32);
            } else {
                n = 0;
                while (isascii(*fmt) && isdigit(*fmt)) {
                    n = 10 * n + todigit(*fmt++);
                }
                --fmt;
            }
            prec = n < 0 ? -1 : n;
            goto rflag;

        case '0':
            flags |= ZEROPAD;
            goto rflag;

        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            n = 0;
            do {
                n = 10 * n + todigit(*fmt);
            } while (isascii(*++fmt) && isdigit(*fmt));
            width = n;
            --fmt;
            goto rflag;

        case 'L':
            flags |= LONGDBL;
            goto rflag;

        case 'h':
            flags |= SHORTINT;
            goto rflag;

        case 'l':
            flags |= LONGINT;
            goto rflag;

        case 'c':
            *(t = buf) = va_arg(argp, char);
            size = 1;
            sign = '\0';
            goto pforw;

        case 'D':
            flags |= LONGINT;
        case 'd':
        case 'i':
            ARG();
            if ((s32)_ulong < 0) {
                _ulong = -_ulong;
                sign = '-';
            }
            base = 10;
            goto number;

        case 'n':
            if (flags & LONGINT) {
                *va_arg(argp, s32*) = cnt;
            } else if (flags & SHORTINT) {
                *va_arg(argp, s16*) = cnt;
            } else {
                *va_arg(argp, s32*) = cnt;
            }
            break;

        case 'O':
            flags |= LONGINT;
        case 'o':
            ARG();
            base = 8;
            goto nosign;

        case 'p':
            _ulong = (u32)va_arg(argp, void*);
            base = 16;
            goto nosign;

        case 's':
            if (!(t = va_arg(argp, char*))) {
                t = "(null)";
            }
            if (prec >= 0) {
                char* p;

                if ((p = memchr(t, 0, prec))) {
                    size = p - t;
                    if (size > prec) {
                        size = prec;
                    }
                } else {
                    size = prec;
                }
            } else {
                size = strlen(t);
            }
            sign = '\0';
            goto pforw;

        case 'U':
            flags |= LONGINT;
        case 'u':
            ARG();
            base = 10;
            goto nosign;

        case 'X':
            //! @bug `%.0X` of 0 skips the reset of digs below: a `%x` or `%p`
            //! that is the next number of the call prints capitals.
            digs = "0123456789ABCDEF";
        case 'x':
            ARG();
            base = 16;
            if ((flags & ALT) && (_ulong != 0)) {
                flags |= HEXPREFIX;
            }
        nosign:
            sign = '\0';
        number:
            if ((dprec = prec) >= 0) {
                flags &= ~ZEROPAD;
            }
            t = buf + BUF;
            if ((_ulong != 0) || (prec != 0)) {
                do {
                    *--t = digs[_ulong % base];
                    _ulong /= base;
                } while (_ulong);
                digs = "0123456789abcdef";
                if ((flags & ALT) && (base == 8) && (*t != '0')) {
                    *--t = '0';
                }
            }
            size = buf + BUF - t;

        pforw:
            fieldsz = size + fpprec;
            if (sign) {
                fieldsz++;
            }
            if (flags & HEXPREFIX) {
                fieldsz += 2;
            }
            //! @bug The sign and the 0x prefix count towards the precision:
            //! `%.3d` of -5 prints -05.
            realsz = dprec > fieldsz ? dprec : fieldsz;

            if (!(flags & (LADJUST | ZEROPAD)) && width) {
                for (n = realsz; n < width; n++) {
                    _putchar(' ');
                }
            }
            if (sign) {
                _putchar(sign);
            }
            if (flags & HEXPREFIX) {
                _putchar('0');
                _putchar(*fmt);
            }
            if ((flags & (LADJUST | ZEROPAD)) == ZEROPAD) {
                for (n = realsz; n < width; n++) {
                    _putchar('0');
                }
            }
            for (n = fieldsz; n < dprec; n++) {
                _putchar('0');
            }
            for (n = size; --n >= 0;) {
                _putchar(*t++);
            }
            while (--fpprec >= 0) {
                _putchar('0');
            }
            if (flags & LADJUST) {
                for (n = realsz; n < width; n++) {
                    _putchar(' ');
                }
            }
            cnt += width > realsz ? width : realsz;
            break;

        case '\0':
            _putchar_flash();
            return cnt;
        default:
            cnt++;
            _putchar(*fmt);
            break;
        }
    }
}
