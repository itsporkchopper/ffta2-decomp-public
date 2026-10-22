#include "types.h"

typedef struct Fmt {
    u8 just;
    u8 sign;
    u8 hasprec;
    u8 alt;
    u8 len;
    u8 conv;
    u8 pad[2];
    s32 width;
    s32 prec;
} Fmt;

extern u64 func_02019cf4(u64 a, u64 b);
extern u64 func_02019d00(u64 a, u64 b);

char *func_0201262c(s64 num, char *buff, Fmt f)
{
    u64 base;
    char *p;
    s32 n;
    s32 digits;
    s32 minus;
    u64 u;

    minus = 0;
    digits = 0;
    p = buff;
    *--p = 0;

    if (num == 0 && f.prec == 0 && !(f.alt && f.conv == 'o')) {
        return p;
    }

    switch (f.conv) {
    case 'd':
    case 'i':
        base = 10;
        if (num < 0) {
            if (num != (s64)0x8000000000000000LL) num = -num;
            minus = 1;
        }
        break;
    case 'o':
        base = 8;
        f.sign = 0;
        break;
    case 'u':
        base = 10;
        f.sign = 0;
        break;
    case 'x':
    case 'X':
        base = 16;
        f.sign = 0;
        break;
    }

    do {
        u = num;
        n = func_02019d00(u, base);
        u = func_02019cf4(u, base);
        num = u;
        if (n < 10) {
            n += '0';
        } else if (f.conv == 'x') {
            n += 'a' - 10;
        } else {
            n += 'A' - 10;
        }
        *--p = n;
        digits++;
    } while (num != 0);

    if (base == 8 && f.alt && *p != '0') {
        *--p = '0';
        digits++;
    }

    if (f.just == 2) {
        f.prec = f.width;
        if (minus || f.sign != 0) f.prec--;
        if (base == 16 && f.alt) f.prec -= 2;
    }

    if (buff - p + f.prec > 509) return 0;

    for (; digits < f.prec; digits++) *--p = '0';

    if (base == 16 && f.alt) {
        *--p = f.conv;
        *--p = '0';
    }

    if (minus) {
        *--p = '-';
    } else if (f.sign == 1) {
        *--p = '+';
    } else if (f.sign == 2) {
        *--p = ' ';
    }
    return p;
}
