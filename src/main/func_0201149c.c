#include "types.h"

typedef struct Out {
    u32 n;
    u8 *p;
    u8 *start;
} Out;

extern void func_020113c0(Out *o, s32 c);
extern void func_020113f0(Out *o, s32 c, s32 n);
extern void func_02011444(Out *o, const char *s, s32 n);
extern u64 func_02019cf4(u64 a, u64 b);

s32 func_0201149c(u8 *buf, u32 max, const char *fmt, char *ap)
{
    u32 left;
    u8 dig[24];
    Out o;
    u8 pre[2];
    const char *pct;
    s32 c;
    u32 flags;
    s32 width;
    s32 prec;
    u32 radix;
    s32 letter;
    s32 n;
    s32 plen;
    s64 sv;
    u64 v;

    o.n = max;
    o.start = buf;
    o.p = buf;
    while (*fmt != 0) {
        c = *fmt;
        if ((u32)(((u8)c ^ 0x20) - 0xa1) < 0x3c) {
            func_020113c0(&o, c);
            c = *++fmt;
            if (c != 0) {
                fmt++;
                func_020113c0(&o, c);
            }
            continue;
        }
        if (c != '%') {
            fmt++;
            func_020113c0(&o, c);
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
            case ' ':
                flags |= 1;
                continue;
            case '+':
                if (fmt[-1] == ' ') {
                    flags |= 2;
                    continue;
                }
                break;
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
            c = *++fmt;
            prec = 0;
            if (c == '*') {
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
            c = *++fmt;
            if (c != 'h') {
                flags |= 0x40;
            } else {
                fmt++;
                flags |= 0x100;
            }
            break;
        case 'l':
            c = *++fmt;
            if (c != 'l') {
                flags |= 0x20;
            } else {
                fmt++;
                flags |= 0x80;
            }
            break;
        }
        switch (*fmt) {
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
        hex:
            flags |= 0x1000;
            radix = 16;
            goto number;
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
            n = 0;
            if (prec < 0) {
                while (str[n] != 0) n++;
            } else {
                while (n < prec && str[n] != 0) n++;
            }
            width -= n;
            if (flags & 8) {
                func_02011444(&o, str, n);
                func_020113f0(&o, ' ', width);
            } else {
                func_020113f0(&o, (flags & 0x10) ? '0' : ' ', width);
                func_02011444(&o, str, n);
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
                    s32 *q = *(s32 **)((ap += 4) - 4);
                    if (!(flags & 0x80)) {
                        *q = cnt;
                    } else {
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
                func_020113c0(&o, '%');
                continue;
            }
            goto deflt;
        default:
        deflt:
            func_02011444(&o, pct, fmt - pct);
            continue;
        }
    number:
        if (flags & 8) flags &= ~0x10;
        if (prec >= 0) {
            flags &= ~0x10;
        } else {
            prec = 1;
        }
        plen = 0;
        if (flags & 0x1000) {
            if (flags & 0x100) {
                v = *(u8 *)((ap += 4) - 4);
            } else if (flags & 0x40) {
                v = *(u16 *)((ap += 4) - 4);
            } else if (!(flags & 0x80)) {
                v = *(u32 *)((ap += 4) - 4);
            } else {
                v = *(u64 *)((ap += 8) - 8);
            }
            flags &= ~3;
            if (flags & 4) {
                if (radix == 16) {
                    if (v != 0) {
                        pre[0] = letter + 0x21;
                        pre[1] = '0';
                        plen = 2;
                    }
                } else if (radix == 8) {
                    pre[0] = '0';
                    plen = 1;
                }
            }
        } else {
            if (flags & 0x100) {
                sv = *(s8 *)((ap += 4) - 4);
            } else if (flags & 0x40) {
                sv = *(s16 *)((ap += 4) - 4);
            } else if (!(flags & 0x80)) {
                sv = *(s32 *)((ap += 4) - 4);
            } else {
                sv = *(s64 *)((ap += 8) - 8);
            }
            if (sv < 0) {
                pre[0] = '-';
                sv = -sv;
                plen = 1;
            } else if (!(sv == 0 && prec == 0)) {
                if (flags & 2) {
                    pre[0] = '+';
                    plen = 1;
                } else if (flags & 1) {
                    pre[0] = ' ';
                    plen = 1;
                }
            }
            v = sv;
        }
        n = 0;
        if (radix == 8) {
            if (v != 0) {
                do {
                    dig[n++] = (v & 7) + '0';
                    v >>= 3;
                } while (v != 0);
            }
        } else if (radix == 10) {
            if ((v >> 32) == 0) {
                u32 lo = (u32)v;
                if (lo != 0) {
                    do {
                        u32 q = lo / 10;
                        dig[n++] = lo - q * 10 + '0';
                        lo = q;
                    } while (lo != 0);
                }
            } else {
                do {
                    u64 q = func_02019cf4(v, 10);
                    dig[n++] = (u32)v - (u32)q * 10 + '0';
                    v = q;
                } while (v != 0);
            }
        } else if (radix == 16) {
            if (v != 0) {
                do {
                    u32 d = (u32)v & 0xf;
                    v >>= 4;
                    dig[n++] = d < 10 ? d + '0' : d + letter;
                } while (v != 0);
            }
        }
        if (plen > 0 && pre[0] == '0') {
            dig[n++] = '0';
            plen = 0;
        }
        prec -= n;
        if (flags & 0x10) {
            s32 t = width - n - plen;
            if (prec < t) prec = t;
        }
        if (prec > 0) width -= prec;
        width -= plen + n;
        left = flags & 8;
        if (!left) func_020113f0(&o, ' ', width);
        while (plen > 0) {
            plen--;
            func_020113c0(&o, pre[plen]);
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
        o.start[max - 1] = 0;
    }
    return (s32)(o.p - o.start);
}
