#include "types.h"

/* NitroSDK STD_TVSNPrintf. Built with mwccarm 2.0/sp1p2 (also matches
   2.0/base and 2.0/sp1), not with the project default 2.0/sp1p5. */

typedef struct StdFormatOutput {
    u32 remaining;
    s8 *cursor;
    s8 *start;
} StdFormatOutput;

extern void StdFormat_PutChar(StdFormatOutput *buffer, s8 character);
extern void StdFormat_FillChar(StdFormatOutput *buffer, s8 character, s32 n);
extern void StdFormat_PutString(StdFormatOutput *buffer, const s8 *src, s32 n);

#define VA_ARG(ap, T) (*(T *)((ap += (sizeof(T) + 3) & ~3) - ((sizeof(T) + 3) & ~3)))

enum {
    F_BLANK = 0x1,
    F_PLUS = 0x2,
    F_SHARP = 0x4,
    F_MINUS = 0x8,
    F_ZERO = 0x10,
    F_L1 = 0x20,
    F_H1 = 0x40,
    F_L2 = 0x80,
    F_H2 = 0x100,
    F_UNSIGNED = 0x1000
};

s32 StdFormat_FormatVaList(s8 *dst, u32 len, const s8 *fmt, s8 *ap)
{
    s8 digitBuffer[24];
    s32 digitCount;
    s8 signPrefix[2];
    s32 signPrefixLength;
    const s8 *formatCursor = fmt;
    StdFormatOutput output;

    output.remaining = len, output.cursor = output.start = dst;

    while (*formatCursor) {
        if ((u32)(((u8)*formatCursor ^ 0x20) - 0xa1) < 0x3c) {
            StdFormat_PutChar(&output, *formatCursor++);
            if (*formatCursor)
                StdFormat_PutChar(&output, *formatCursor++);
        } else if (*formatCursor != '%') {
            StdFormat_PutChar(&output, *formatCursor++);
        } else {
            s32 flags = 0, width = 0, precision = -1, radix = 10;
            s8 hex = 'a' - 10;
            const s8 *specStart = formatCursor;
            for (;;) {
                switch (*++formatCursor) {
                case '+':
                    if (formatCursor[-1] != ' ')
                        break;
                    flags |= F_PLUS;
                    continue;
                case ' ':
                    flags |= F_BLANK;
                    continue;
                case '-':
                    flags |= F_MINUS;
                    continue;
                case '0':
                    flags |= F_ZERO;
                    continue;
                }
                break;
            }
            if (*formatCursor == '*') {
                ++formatCursor, width = VA_ARG(ap, s32);
                if (width < 0)
                    width = -width, flags |= F_MINUS;
            } else {
                while ((*formatCursor >= '0') && (*formatCursor <= '9'))
                    width = (width * 10) + *formatCursor++ - '0';
            }
            if (*formatCursor == '.') {
                ++formatCursor, precision = 0;
                if (*formatCursor == '*') {
                    ++formatCursor, precision = VA_ARG(ap, s32);
                    if (precision < 0)
                        precision = -1;
                } else {
                    while ((*formatCursor >= '0') && (*formatCursor <= '9'))
                        precision = (precision * 10) + *formatCursor++ - '0';
                }
            }
            switch (*formatCursor) {
            case 'h':
                if (*++formatCursor != 'h')
                    flags |= F_H1;
                else
                    ++formatCursor, flags |= F_H2;
                break;
            case 'l':
                if (*++formatCursor != 'l')
                    flags |= F_L1;
                else
                    ++formatCursor, flags |= F_L2;
                break;
            }
            switch (*formatCursor) {
            case 'd':
            case 'i':
                goto put_integer;
            case 'o':
                radix = 8;
                flags |= F_UNSIGNED;
                goto put_integer;
            case 'u':
                flags |= F_UNSIGNED;
                goto put_integer;
            case 'X':
                hex = 'A' - 10;
                goto put_hexadecimal;
            case 'x':
                goto put_hexadecimal;
            case 'p':
                flags |= F_SHARP;
                precision = 8;
                goto put_hexadecimal;
            case 'c':
                if (precision >= 0)
                    goto put_invalid;
                {
                    s32 c = VA_ARG(ap, s32);
                    width -= 1;
                    if (flags & F_MINUS) {
                        StdFormat_PutChar(&output, (s8)c);
                        StdFormat_FillChar(&output, ' ', width);
                    } else {
                        s8 pad = (s8)((flags & F_ZERO) ? '0' : ' ');
                        StdFormat_FillChar(&output, pad, width);
                        StdFormat_PutChar(&output, (s8)c);
                    }
                    ++formatCursor;
                }
                break;
            case 's': {
                s32 n_bufs = 0;
                const s8 *p_bufs = VA_ARG(ap, const s8 *);
                if (precision < 0) {
                    while (p_bufs[n_bufs])
                        ++n_bufs;
                } else {
                    while ((n_bufs < precision) && p_bufs[n_bufs])
                        ++n_bufs;
                }
                width -= n_bufs;
                if (flags & F_MINUS) {
                    StdFormat_PutString(&output, p_bufs, n_bufs);
                    StdFormat_FillChar(&output, ' ', width);
                } else {
                    s8 pad = (s8)((flags & F_ZERO) ? '0' : ' ');
                    StdFormat_FillChar(&output, pad, width);
                    StdFormat_PutString(&output, p_bufs, n_bufs);
                }
                ++formatCursor;
            } break;
            case 'n': {
                s32 count = output.cursor - output.start;
                if (flags & F_H2)
                    ;
                else if (flags & F_H1)
                    *VA_ARG(ap, s16 *) = (s16)count;
                else if (flags & F_L2)
                    *VA_ARG(ap, u64 *) = (u64)count;
                else
                    *VA_ARG(ap, s32 *) = count;
            }
                ++formatCursor;
                break;
            case '%':
                if (specStart + 1 != formatCursor)
                    goto put_invalid;
                StdFormat_PutChar(&output, *formatCursor++);
                break;
            default:
                goto put_invalid;
            put_invalid:
                StdFormat_PutString(&output, specStart, formatCursor - specStart);
                break;
            put_hexadecimal:
                radix = 16;
                flags |= F_UNSIGNED;
            put_integer: {
                u64 value = 0;
                signPrefixLength = 0;
                if (flags & F_MINUS)
                    flags &= ~F_ZERO;
                if (precision < 0)
                    precision = 1;
                else
                    flags &= ~F_ZERO;
                if (flags & F_UNSIGNED) {
                    if (flags & F_H2)
                        value = VA_ARG(ap, u8);
                    else if (flags & F_H1)
                        value = VA_ARG(ap, u16);
                    else if (flags & F_L2)
                        value = VA_ARG(ap, u64);
                    else
                        value = VA_ARG(ap, u32);
                    flags &= ~(F_PLUS | F_BLANK);
                    if (flags & F_SHARP) {
                        if (radix == 16) {
                            if (value != 0) {
                                signPrefix[0] = (s8)(hex + ('x' - 'a' + 10));
                                signPrefix[1] = '0';
                                signPrefixLength = 2;
                            }
                        } else if (radix == 8) {
                            signPrefix[0] = '0';
                            signPrefixLength = 1;
                        }
                    }
                } else {
                    if (flags & F_H2)
                        value = VA_ARG(ap, s8);
                    else if (flags & F_H1)
                        value = VA_ARG(ap, s16);
                    else if (flags & F_L2)
                        value = VA_ARG(ap, u64);
                    else
                        value = VA_ARG(ap, s32);
                    if ((value >> 32) & 0x80000000) {
                        value = ~value + 1;
                        signPrefix[0] = '-';
                        signPrefixLength = 1;
                    } else {
                        if (value || precision) {
                            if (flags & F_PLUS) {
                                signPrefix[0] = '+';
                                signPrefixLength = 1;
                            } else if (flags & F_BLANK) {
                                signPrefix[0] = ' ';
                                signPrefixLength = 1;
                            }
                        }
                    }
                }
                digitCount = 0;
                switch (radix) {
                case 8:
                    while (value != 0) {
                        s32 d = (s32)(value & 0x07);
                        value >>= 3;
                        digitBuffer[digitCount++] = (s8)(d + '0');
                    }
                    break;
                case 10:
                    if ((value >> 32) == 0) {
                        u32 v = (u32)value;
                        while (v != 0) {
                            u32 r = v / 10;
                            s32 d = (s32)(v - (r * 10));
                            v = r;
                            digitBuffer[digitCount++] = (s8)(d + '0');
                        }
                    } else {
                        while (value != 0) {
                            u64 r = value / 10;
                            s32 d = (s32)(value - (r * 10));
                            value = r;
                            digitBuffer[digitCount++] = (s8)(d + '0');
                        }
                    }
                    break;
                case 16:
                    while (value != 0) {
                        s32 d = (s32)(value & 0x0f);
                        value >>= 4;
                        digitBuffer[digitCount++] = (s8)((d < 10) ? (d + '0') : (d + hex));
                    }
                    break;
                }
                if ((signPrefixLength > 0) && (signPrefix[0] == '0')) {
                    signPrefixLength = 0;
                    digitBuffer[digitCount++] = '0';
                }
            }
                goto put_to_stream;
            put_to_stream: {
                s32 zeroPadCount = precision - digitCount;
                if (flags & F_ZERO) {
                    if (zeroPadCount < width - digitCount - signPrefixLength)
                        zeroPadCount = width - digitCount - signPrefixLength;
                }
                if (zeroPadCount > 0)
                    width -= zeroPadCount;
                width -= signPrefixLength + digitCount;
                if (!(flags & F_MINUS))
                    StdFormat_FillChar(&output, ' ', width);
                while (signPrefixLength > 0)
                    StdFormat_PutChar(&output, signPrefix[--signPrefixLength]);
                StdFormat_FillChar(&output, '0', zeroPadCount);
                while (digitCount > 0)
                    StdFormat_PutChar(&output, digitBuffer[--digitCount]);
                if (flags & F_MINUS)
                    StdFormat_FillChar(&output, ' ', width);
                ++formatCursor;
            } break;
            }
        }
    }
    if (output.remaining != 0)
        *output.cursor = '\0';
    else if (len != 0)
        *(output.start + len - 1) = '\0';
    return output.cursor - output.start;
}
