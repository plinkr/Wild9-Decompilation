// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/c/sprintf.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "psyq/stdarg.h" // IWYU pragma: keep

s32 sprintf(char* out, const char* f, ...) {
    char buf[0x200];
    PrintfInfo info;
    s32* args;
    char* hexChars;
    s32 written;
    u32 num;
    s32 len;
    char* bufPtr;
    u32 ch;

    args = (s32*)&f + 1;
    ch = *f;
    written = 0;
    for (; ch = *f, ch != 0; ++f) {
        if (ch != '%') {
            out[written++] = ch;
            continue;
        }
        info = D_800753F8;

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
            while (ch >= '0' && ch <= '9') {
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
                while (ch >= '0' && ch <= '9') {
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

    loop_30:
        switch (ch) {
        case 'h':
            info.isHalf = 1;
            ch = *++f;
            goto loop_30;

        case 'l':
            info.isLong = 1;
            ch = *++f;
            goto loop_30;

        case 'L':
            info.isLongLong = 1;
            ch = *++f;
            goto loop_30;

        case 'd':
        case 'i':
            if (info.isLong) {
                num = *args++;
            } else {
                num = *args++;
            }
            if (info.isHalf) {
                num = (s16)num;
            }
            if ((s32)num < 0) {
                num = -num;
                info.leadingChar = '-';
            } else {
                if (info.prependPlus) {
                    info.leadingChar = '+';
                }
            }
            goto printDec;

        case 'u':
            if (info.isLong) {
                num = *args++;
            } else {
                num = *args++;
            }
            if (info.isHalf) {
                num = (u16)num;
            }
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
            if (info.isLong) {
                num = *args++;
            } else {
                num = *args++;
            }
            if (info.isHalf) {
                num = (u16)num;
            }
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
            // !FAKE: the same variable as in the decimal fill.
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
            hexChars = D_80069418;
            goto printHex;
        case 'x':
            hexChars = D_8006942C;
        printHex:
            if (info.isLong) {
                num = *args++;
            } else {
                num = *args++;
            }
            if (info.isHalf) {
                num = (u16)num;
            }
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
                len = *(u8*)bufPtr++;
                if (info.usePrecision) {
                    if (info.precision < len) {
                        len = info.precision;
                    }
                }
            } else if (!info.usePrecision) {
                len = strlen(bufPtr);
            } else {
                char* ptr = memchr((u8*)bufPtr, 0, info.precision);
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
                *(s32*)bufPtr = written;
            } else {
                *(s32*)bufPtr = written;
            }
            continue;

        default:
            if (ch == '%') {
                out[written++] = ch;
                continue;
            } else {
                goto end;
            }
        }
        if (len < info.width && !info.leftJustified) {
            while (len < info.width) {
                out[written++] = ' ';
                info.width--;
            }
        }
        memmove((u8*)&out[written], (u8*)bufPtr, len);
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
