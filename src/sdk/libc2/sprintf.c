// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBC2 SPRINTF.OBJ. Its string literals and its jump table replace the labels
// D_80069418, D_8006942C and jtbl_80069440 (config/unit_labels.txt).
// Ported from psy-q-decomp src/c/sprintf.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "psyq/libc2.h"

static PrintfInfo s_DefaultFormat = {0};

// The `do {} while (0)` is part of the match: without it GCC loads the flags of
// `info` in the delay slot of the load of `args`, where the ROM has a nop.
#define NARROW_HALF(type)                                                      \
    do {                                                                       \
        if (info.isHalf) {                                                     \
            num = (type)num;                                                   \
        }                                                                      \
    } while (0)

s32 sprintf(char* out, const char* f, ...) {
    //! @bug A precision above sizeof(buf) writes below buf.
    char buf[0x200];
    PrintfInfo info;
    s32* args = (s32*)&f + 1;
    char* hexChars;
    s32 written = 0;
    s32 num;
    s32 len;
    char* bufPtr;
    u32 ch;

    for (; (ch = *f) != 0; ++f) {
        if (ch != '%') {
            out[written++] = ch;
            continue;
        }
        info = s_DefaultFormat;

        while (1) {
            ch = *++f;
            if (ch == '-') {
                info.leftJustified = 1;
            } else if (ch == '+') {
                info.prependPlus = 1;
            } else if (ch == ' ') {
                info.leadingChar = ' ';
            } else if (ch == '#') {
                info.alternativeForm = 1;
            } else if (ch == '0') {
                info.leadingZeros = 1;
            } else {
                break;
            }
        }

        if (ch == '*') {
            info.width = *args++;
            if (info.width < 0) {
                info.width = -info.width;
                info.leftJustified = 1;
            }
            ch = *++f;
        } else {
            while ((ch >= '0') && (ch <= '9')) {
                info.width = (info.width * 10) + (ch - '0');
                ch = *++f;
            }
        }
        if (ch == '.') {
            ch = *++f;
            if (ch == '*') {
                info.precision = *args++;
                ch = *++f;
            } else {
                while ((ch >= '0') && (ch <= '9')) {
                    info.precision = (info.precision * 10) + (ch - '0');
                    ch = *++f;
                }
            }
            if (info.precision >= 0) {
                info.usePrecision = 1;
            }
        }

        // The end of `buf`, reached from the frame as upstream does
        // (`&buf[sizeof(buf)]` changes the code).
        bufPtr = (char*)&args - sizeof(PrintfInfo) - 4;

        if (info.leftJustified) {
            info.leadingZeros = 0;
        }

    modifiers:
        switch (ch) {
        case 'h':
            info.isHalf = 1;
            ch = *++f;
            goto modifiers;

        case 'l':
            info.isLong = 1;
            ch = *++f;
            goto modifiers;

        case 'L':
            info.isLongLong = 1;
            ch = *++f;
            goto modifiers;

        case 'd':
        case 'i':
            num = *args++;
            NARROW_HALF(s16);
            if (num < 0) {
                num = -num;
                info.leadingChar = '-';
            } else if (info.prependPlus) {
                info.leadingChar = '+';
            }
            goto printDec;

        case 'u':
            num = *args++;
            NARROW_HALF(u16);
            info.leadingChar = '\0';
        printDec:
            if (!info.usePrecision) {
                if (info.leadingZeros) {
                    info.precision = info.width;
                    if (info.leadingChar != '\0') {
                        info.precision = info.width - 1;
                    }
                }
                if (info.precision <= 0) {
                    info.precision = 1;
                }
            }
            len = 0;
            while (num != 0) {
                *--bufPtr = (num % 10U) + '0';
                num /= 10U;
                len++;
            }
            // !FAKE: a variable, not a literal: loop.c would otherwise
            // combine this '0' with the flag loop's and keep it in a saved
            // register for the whole loop (the ROM reloads it here, frame
            // 0x248). Upstream stores the literal.
            {
                char c = '0';

                while (len < info.precision) {
                    *--bufPtr = c;
                    len++;
                }
            }
            if (info.leadingChar != '\0') {
                *--bufPtr = info.leadingChar;
                len++;
            }
            break;

        case 'o':
            num = *args++;
            NARROW_HALF(u16);
            if (!info.usePrecision) {
                if (info.leadingZeros) {
                    info.precision = info.width;
                }
                if (info.precision <= 0) {
                    info.precision = 1;
                }
            }
            len = 0;
            while (num != 0) {
                *--bufPtr = (num % 8U) + '0';
                num /= 8U;
                len++;
            }
            if (info.alternativeForm && (len != 0) && (*bufPtr != '0')) {
                *--bufPtr = '0';
                len++;
            }
            // !FAKE: a variable for the same reason as in the decimal fill.
            {
                char c = '0';

                while (len < info.precision) {
                    *--bufPtr = c;
                    len++;
                }
            }
            break;

        case 'p':
            info.precision = 8;
            info.usePrecision = 1;
            info.isLong = 1;

        case 'X':
            hexChars = "0123456789ABCDEF";
            goto printHex;
        case 'x':
            hexChars = "0123456789abcdef";
        printHex:
            num = *args++;
            NARROW_HALF(u16);
            if (!info.usePrecision) {
                if (info.leadingZeros) {
                    info.precision = info.width;
                    if (info.alternativeForm) {
                        info.precision = info.width - 2;
                    }
                }
                if (info.precision <= 0) {
                    info.precision = 1;
                }
            }
            len = 0;
            while (num != 0) {
                *--bufPtr = hexChars[num % 16U];
                num /= 16U;
                len++;
            }
            while (len < info.precision) {
                *--bufPtr = '0';
                len++;
            }
            //! @bug `%#x` of 0 gets the prefix, unlike in prnt.
            if (info.alternativeForm) {
                *--bufPtr = ch;
                *--bufPtr = '0';
                len += 2;
            }
            break;

        case 'c':
            *--bufPtr = *args++;
            len = 1;
            break;

        case 's':
            bufPtr = (char*)*args++;
            if (info.alternativeForm) {
                len = (u8)*bufPtr++;
                if (info.usePrecision) {
                    if (info.precision < len) {
                        len = info.precision;
                    }
                }
            } else if (!info.usePrecision) {
                len = strlen(bufPtr);
            } else {
                char* ptr = memchr(bufPtr, 0, info.precision);
                if (ptr == NULL) {
                    len = info.precision;
                } else {
                    len = ptr - bufPtr;
                }
            }
            break;

        case 'n':
            bufPtr = (char*)*args++;
            if (info.isHalf) {
                *(s16*)bufPtr = written;
            } else if (info.isLong) {
                // Merging this branch with the next one changes the code.
                *(s32*)bufPtr = written;
            } else {
                *(s32*)bufPtr = written;
            }
            continue;

        default:
            if (ch == '%') {
                out[written++] = ch;
                continue;
            }
            goto end;
        }
        if ((len < info.width) && !info.leftJustified) {
            while (len < info.width) {
                out[written++] = ' ';
                info.width--;
            }
        }
        memmove(&out[written], bufPtr, len);
        written += len;
        while (len < info.width) {
            out[written++] = ' ';
            len++;
        }
    }
end:
    out[written] = 0;
    return written;
}
