#include "types.h"
#pragma opt_common_subs off
#pragma opt_lifetimes off

typedef struct Out {
    u32 n;
    u8 *p;
    u8 *start;
} Out;

extern void func_020113c0(Out *o, s8 c);
extern void func_020113f0(Out *o, s8 c, s32 n);
extern void func_02011444(Out *o, const char *s, s32 n);
extern u64 _ll_udiv(u64 a, u64 b);

s32 func_0201149c(u8 *buf, u32 max, const char *fmt, char *ap)
{
    u32 left;
    s8 dig[24];
    Out o;
    s8 pre[2];
    const char *pct;
    s32 c;
    s8 ch;
    u32 flags;
    s32 width;
    s32 prec;
    u32 radix;
    s32 letter;
    s32 n;
    u64 v;
    u64 q64;

    o.n = max;
    o.start = buf;
    o.p = buf;
    while (*fmt != 0) {
        ch = *fmt;
        if ((u32)(((u8)ch ^ 0x20) - 0xa1) < 0x3c) {
            func_020113c0(&o, ch);
            ch = *++fmt;
            if (ch != 0) {
                fmt++;
                func_020113c0(&o, ch);
            }
            continue;
        }
        if (ch != '%') {
            fmt++;
            func_020113c0(&o, ch);
            continue;
        }
        flags = 0;
        width = 0;
        pct = fmt;
        prec = -1;
        radix = 10;
        letter = 0x57;
        for (;;) {
            c = *++fmt;
            switch (c) {
            case '+':
                if (fmt[-1] == ' ') {
                    flags |= 2;
                    continue;
                }
                break;
            case ' ':
                flags |= 1;
                continue;
            case '-':
                flags |= 8;
                continue;
            case '0':
                flags |= 0x10;
                continue;
            }
            break;
        }
        if (c == '*') {
            width = *(s32 *)((ap += 4) - 4);
            fmt++;
            if (width < 0) {
                width = -width;
                flags |= 8;
            }
        } else {
            goto wcond;
        wbody:
            c = *fmt++;
            width = width * 10 + c - '0';
        wcond:
            c = *fmt;
            if (c >= '0' && c <= '9') goto wbody;
        }
        if (*fmt == '.') {
            prec = 0;
            if (*++fmt == '*') {
                prec = *(s32 *)((ap += 4) - 4);
                fmt++;
                if (prec < 0) prec = -1;
            } else {
                goto pcond;
            pbody:
                c = *fmt++;
                prec = prec * 10 + c - '0';
            pcond:
                c = *fmt;
                if (c >= '0' && c <= '9') goto pbody;
            }
        }
        switch (*fmt) {
        case 'h':
            if (*++fmt != 'h') {
                flags |= 0x40;
            } else {
                fmt++;
                flags |= 0x100;
            }
            break;
        case 'l':
            if (*++fmt != 'l') {
                flags |= 0x20;
            } else {
                fmt++;
                flags |= 0x80;
            }
            break;
        }
        ch = *fmt;
        switch (ch) {
        case 'o':
            flags |= 0x1000;
            radix = 8;
            goto number;
        case 'u':
            flags |= 0x1000;
            goto number;
        case 'X':
            letter = 0x37;
            goto hex;
        case 'p':
            flags |= 4;
            prec = 8;
            goto hex;
        case 'x':
            goto hex;
        case 'd':
        case 'i':
            goto number;
        case 'c':
            if (prec >= 0) goto deflt;
            c = *(s32 *)((ap += 4) - 4);
            if (flags & 8) {
                func_020113c0(&o, (s8)c);
                func_020113f0(&o, ' ', width - 1);
            } else {
                func_020113f0(&o, (flags & 0x10) ? '0' : ' ', width - 1);
                func_020113c0(&o, (s8)c);
            }
            fmt++;
            continue;
        case 's': {
            const char *str = *(char **)((ap += 4) - 4);
            c = 0;
            if (prec < 0) {
                while (str[c] != 0) c++;
            } else {
                while (c < prec && str[c] != 0) c++;
            }
            width -= c;
            if (flags & 8) {
                func_02011444(&o, str, c);
                func_020113f0(&o, ' ', width);
            } else {
                func_020113f0(&o, (flags & 0x10) ? '0' : ' ', width);
                func_02011444(&o, str, c);
            }
            fmt++;
            continue;
        }
        case 'n': {
            s32 cnt = (s32)(o.p - o.start);
            if (!(flags & 0x100)) {
                if (flags & 0x40) {
                    *(s16 *)*(void **)((ap += 4) - 4) = cnt;
                } else {
                    ap += 4;
                    if (!(flags & 0x80)) {
                        **(s32 **)(ap - 4) = cnt;
                    } else {
                        s32 *q = *(s32 **)(ap - 4);
                        q[0] = cnt;
                        q[1] = cnt >> 31;
                    }
                }
            }
            fmt++;
            continue;
        }
        case '%':
            if (pct + 1 == fmt) {
                fmt++;
                func_020113c0(&o, ch);
                continue;
            }
            goto deflt;
        default:
        deflt:
            func_02011444(&o, pct, fmt - pct);
            continue;
        }
    hex:
        flags |= 0x1000;
        radix = 16;
    number:
        c = 0;
        if (flags & 8) flags &= ~0x10;
        if (prec >= 0) {
            flags &= ~0x10;
        } else {
            prec = 1;
        }
        if (flags & 0x1000) {
            if (flags & 0x100) {
                v = *(u8 *)((ap += 4) - 4);
            } else if (flags & 0x40) {
                v = *(u16 *)((ap += 4) - 4);
            } else if (flags & 0x80) {
                v = *(u64 *)((ap += 8) - 8);
            } else {
                v = *(u32 *)((ap += 4) - 4);
            }
            flags &= ~3;
            if (flags & 4) {
                if (radix == 16) {
                    if (v != 0) {
                        pre[0] = letter + 0x21;
                        pre[1] = '0';
                        c = 2;
                    }
                } else if (radix == 8) {
                    pre[0] = '0';
                    c = 1;
                }
            }
        } else {
            if (flags & 0x100) {
                v = *(s8 *)((ap += 4) - 4);
            } else if (flags & 0x40) {
                v = *(s16 *)((ap += 4) - 4);
            } else if (flags & 0x80) {
                v = *(s64 *)((ap += 8) - 8);
            } else {
                v = *(s32 *)((ap += 4) - 4);
            }
            if ((v & 0x8000000000000000LL) != 0) {
                u64 inverse = ~v;
                pre[0] = '-';
                v = inverse + 1;
                c = 1;
            } else if (!(v == 0 && prec == 0)) {
                if (flags & 2) {
                    pre[0] = '+';
                    c = 1;
                } else if (flags & 1) {
                    pre[0] = ' ';
                    c = 1;
                }
            }
        }
        n = 0;
        switch (radix) {
        case 8:
            if (v != 0) {
                do {
                    dig[n] = (u32)(v & 7) + '0';
                    v >>= 3;
                    n++;
                } while (v != 0);
            }
            break;
        case 10:
            if ((v >> 32) == 0) {
                u32 lo = (u32)v;
                if (lo != 0) {
                    do {
                        u32 q = lo / 10;
                        u32 rem = lo - q * 10;
                        lo = q;
                        dig[n++] = rem + '0';
                    } while (lo != 0);
                }
            } else if (v != 0) {
                do {
                    q64 = _ll_udiv(v, 10);
                    dig[n++] = (u32)(v - q64 * 10) + '0';
                    v = q64;
                } while ((u32)(q64 >> 32) != 0 || (u32)q64 != 0);
            }
            break;
        case 16:
            if (v != 0) {
                do {
                    s32 d = (u32)(v & 0xf);
                    v >>= 4;
                    radix = d >= 10 ? d + letter : d + '0';
                    dig[n++] = radix;
                    radix = 0;
                } while ((u32)(v >> 32) != radix || (u32)v != radix);
            }
            break;
        }
        if (c > 0 && pre[0] == '0') {
            dig[n++] = '0';
            c = 0;
        }
        prec -= n;
        if (flags & 0x10) {
            s32 t = width - n - c;
            if (prec < t) prec = t;
        }
        if (prec > 0) width -= prec;
        width -= c + n;
        left = flags & 8;
        if (!left) func_020113f0(&o, ' ', width);
        while (c > 0) {
            c--;
            func_020113c0(&o, pre[c]);
        }
        func_020113f0(&o, '0', prec);
        while (n > 0) {
            n--;
            func_020113c0(&o, dig[n]);
        }
        if (left) func_020113f0(&o, ' ', width);
        fmt++;
    }
    if (o.n != 0) {
        *o.p = 0;
    } else if (max != 0) {
        (o.start + max)[-1] = 0;
    }
    return (s32)(o.p - o.start);
}
