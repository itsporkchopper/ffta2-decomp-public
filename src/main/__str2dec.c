#include "types.h"

typedef struct {
    s8 sign;
    s8 unused;
    s16 exp;
    struct {
        u8 length;
        u8 text[36];
    } sig;
} decimal;

extern void MslDecimal_IncrementDigits(decimal *, s32);

void __str2dec(decimal *d, const char *s, s16 exp)
{
    s32 i;

    d->exp = exp;
    d->sign = 0;
    for (i = 0; i < 32 && *s != 0; i++) {
        d->sig.text[i] = *s++ - '0';
    }
    d->sig.length = i;
    if (*s == 0) {
        return;
    }
    if (*s < 5) {
        return;
    }
    if (*s > 5) {
        goto up;
    }
    {
        const char *p = s + 1;
        while (*p != 0) {
            if (*p != '0') {
                goto up;
            }
            p++;
        }
        if (!(d->sig.text[i - 1] & 1)) {
            return;
        }
    }
up:
    MslDecimal_IncrementDigits(d, d->sig.length);
}
