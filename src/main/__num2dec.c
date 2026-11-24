#include "types.h"

typedef struct {
    s8 sign;
    s8 unused;
    s16 exp;
    struct {
        u8 length;
        u8 text[32];
    } sig;
} decimal;

typedef struct {
    s8 style;
    s8 pad;
    s16 digits;
} decform;

extern void MslDecimal_ConvertDoubleDigits(decimal *, double);
extern void MslDecimal_RoundToDigits(decimal *, s32);

void __num2dec(const decform *f, double x, decimal *d)
{
    s32 digits = f->digits;
    s32 i;

    MslDecimal_ConvertDoubleDigits(d, x);
    if (d->sig.text[0] > 9) {
        return;
    }
    if (digits > 32) {
        digits = 32;
    }
    MslDecimal_RoundToDigits(d, digits);
    while (d->sig.length < digits) {
        d->sig.text[d->sig.length++] = 0;
    }
    d->exp -= d->sig.length - 1;
    for (i = 0; i < d->sig.length; i++) {
        d->sig.text[i] += '0';
    }
}
