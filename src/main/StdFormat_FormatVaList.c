#include "types.h"

/* NitroSDK STD_TVSNPrintf. Built with mwccarm 2.0/sp1p2 (also matches
   2.0/base and 2.0/sp1), not with the project default 2.0/sp1p5. */

typedef struct Out {
    u32 n;
    s8 *p;
    s8 *start;
} Out;

extern void StdFormat_PutChar(Out *o, s8 c);
extern void StdFormat_FillChar(Out *o, s8 c, s32 n);
extern void StdFormat_PutString(Out *o, const s8 *s, s32 n);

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
    s8 buf[24];
    s32 n_buf;
    s8 prefix[2];
    s32 n_prefix;
    const s8 *s = fmt;
    Out str;

    str.n = len, str.p = str.start = dst;

    while (*s) {
        if ((u32)(((u8)*s ^ 0x20) - 0xa1) < 0x3c) {
            StdFormat_PutChar(&str, *s++);
            if (*s)
                StdFormat_PutChar(&str, *s++);
        } else if (*s != '%') {
            StdFormat_PutChar(&str, *s++);
        } else {
            s32 flag = 0, width = 0, precision = -1, radix = 10;
            s8 hex = 'a' - 10;
            const s8 *p_start = s;
            for (;;) {
                switch (*++s) {
                case '+':
                    if (s[-1] != ' ')
                        break;
                    flag |= F_PLUS;
                    continue;
                case ' ':
                    flag |= F_BLANK;
                    continue;
                case '-':
                    flag |= F_MINUS;
                    continue;
                case '0':
                    flag |= F_ZERO;
                    continue;
                }
                break;
            }
            if (*s == '*') {
                ++s, width = VA_ARG(ap, s32);
                if (width < 0)
                    width = -width, flag |= F_MINUS;
            } else {
                while ((*s >= '0') && (*s <= '9'))
                    width = (width * 10) + *s++ - '0';
            }
            if (*s == '.') {
                ++s, precision = 0;
                if (*s == '*') {
                    ++s, precision = VA_ARG(ap, s32);
                    if (precision < 0)
                        precision = -1;
                } else {
                    while ((*s >= '0') && (*s <= '9'))
                        precision = (precision * 10) + *s++ - '0';
                }
            }
            switch (*s) {
            case 'h':
                if (*++s != 'h')
                    flag |= F_H1;
                else
                    ++s, flag |= F_H2;
                break;
            case 'l':
                if (*++s != 'l')
                    flag |= F_L1;
                else
                    ++s, flag |= F_L2;
                break;
            }
            switch (*s) {
            case 'd':
            case 'i':
                goto put_integer;
            case 'o':
                radix = 8;
                flag |= F_UNSIGNED;
                goto put_integer;
            case 'u':
                flag |= F_UNSIGNED;
                goto put_integer;
            case 'X':
                hex = 'A' - 10;
                goto put_hexadecimal;
            case 'x':
                goto put_hexadecimal;
            case 'p':
                flag |= F_SHARP;
                precision = 8;
                goto put_hexadecimal;
            case 'c':
                if (precision >= 0)
                    goto put_invalid;
                {
                    s32 c = VA_ARG(ap, s32);
                    width -= 1;
                    if (flag & F_MINUS) {
                        StdFormat_PutChar(&str, (s8)c);
                        StdFormat_FillChar(&str, ' ', width);
                    } else {
                        s8 pad = (s8)((flag & F_ZERO) ? '0' : ' ');
                        StdFormat_FillChar(&str, pad, width);
                        StdFormat_PutChar(&str, (s8)c);
                    }
                    ++s;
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
                if (flag & F_MINUS) {
                    StdFormat_PutString(&str, p_bufs, n_bufs);
                    StdFormat_FillChar(&str, ' ', width);
                } else {
                    s8 pad = (s8)((flag & F_ZERO) ? '0' : ' ');
                    StdFormat_FillChar(&str, pad, width);
                    StdFormat_PutString(&str, p_bufs, n_bufs);
                }
                ++s;
            } break;
            case 'n': {
                s32 count = str.p - str.start;
                if (flag & F_H2)
                    ;
                else if (flag & F_H1)
                    *VA_ARG(ap, s16 *) = (s16)count;
                else if (flag & F_L2)
                    *VA_ARG(ap, u64 *) = (u64)count;
                else
                    *VA_ARG(ap, s32 *) = count;
            }
                ++s;
                break;
            case '%':
                if (p_start + 1 != s)
                    goto put_invalid;
                StdFormat_PutChar(&str, *s++);
                break;
            default:
                goto put_invalid;
            put_invalid:
                StdFormat_PutString(&str, p_start, s - p_start);
                break;
            put_hexadecimal:
                radix = 16;
                flag |= F_UNSIGNED;
            put_integer: {
                u64 val = 0;
                n_prefix = 0;
                if (flag & F_MINUS)
                    flag &= ~F_ZERO;
                if (precision < 0)
                    precision = 1;
                else
                    flag &= ~F_ZERO;
                if (flag & F_UNSIGNED) {
                    if (flag & F_H2)
                        val = VA_ARG(ap, u8);
                    else if (flag & F_H1)
                        val = VA_ARG(ap, u16);
                    else if (flag & F_L2)
                        val = VA_ARG(ap, u64);
                    else
                        val = VA_ARG(ap, u32);
                    flag &= ~(F_PLUS | F_BLANK);
                    if (flag & F_SHARP) {
                        if (radix == 16) {
                            if (val != 0) {
                                prefix[0] = (s8)(hex + ('x' - 'a' + 10));
                                prefix[1] = '0';
                                n_prefix = 2;
                            }
                        } else if (radix == 8) {
                            prefix[0] = '0';
                            n_prefix = 1;
                        }
                    }
                } else {
                    if (flag & F_H2)
                        val = VA_ARG(ap, s8);
                    else if (flag & F_H1)
                        val = VA_ARG(ap, s16);
                    else if (flag & F_L2)
                        val = VA_ARG(ap, u64);
                    else
                        val = VA_ARG(ap, s32);
                    if ((val >> 32) & 0x80000000) {
                        val = ~val + 1;
                        prefix[0] = '-';
                        n_prefix = 1;
                    } else {
                        if (val || precision) {
                            if (flag & F_PLUS) {
                                prefix[0] = '+';
                                n_prefix = 1;
                            } else if (flag & F_BLANK) {
                                prefix[0] = ' ';
                                n_prefix = 1;
                            }
                        }
                    }
                }
                n_buf = 0;
                switch (radix) {
                case 8:
                    while (val != 0) {
                        s32 d = (s32)(val & 0x07);
                        val >>= 3;
                        buf[n_buf++] = (s8)(d + '0');
                    }
                    break;
                case 10:
                    if ((val >> 32) == 0) {
                        u32 v = (u32)val;
                        while (v != 0) {
                            u32 r = v / 10;
                            s32 d = (s32)(v - (r * 10));
                            v = r;
                            buf[n_buf++] = (s8)(d + '0');
                        }
                    } else {
                        while (val != 0) {
                            u64 r = val / 10;
                            s32 d = (s32)(val - (r * 10));
                            val = r;
                            buf[n_buf++] = (s8)(d + '0');
                        }
                    }
                    break;
                case 16:
                    while (val != 0) {
                        s32 d = (s32)(val & 0x0f);
                        val >>= 4;
                        buf[n_buf++] = (s8)((d < 10) ? (d + '0') : (d + hex));
                    }
                    break;
                }
                if ((n_prefix > 0) && (prefix[0] == '0')) {
                    n_prefix = 0;
                    buf[n_buf++] = '0';
                }
            }
                goto put_to_stream;
            put_to_stream: {
                s32 n_pad = precision - n_buf;
                if (flag & F_ZERO) {
                    if (n_pad < width - n_buf - n_prefix)
                        n_pad = width - n_buf - n_prefix;
                }
                if (n_pad > 0)
                    width -= n_pad;
                width -= n_prefix + n_buf;
                if (!(flag & F_MINUS))
                    StdFormat_FillChar(&str, ' ', width);
                while (n_prefix > 0)
                    StdFormat_PutChar(&str, prefix[--n_prefix]);
                StdFormat_FillChar(&str, '0', n_pad);
                while (n_buf > 0)
                    StdFormat_PutChar(&str, buf[--n_buf]);
                if (flag & F_MINUS)
                    StdFormat_FillChar(&str, ' ', width);
                ++s;
            } break;
            }
        }
    }
    if (str.n != 0)
        *str.p = '\0';
    else if (len != 0)
        *(str.start + len - 1) = '\0';
    return str.p - str.start;
}
