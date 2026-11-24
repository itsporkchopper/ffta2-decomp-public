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

void MslDecimal_MultiplySignificands(decimal *result, const decimal *x, const decimal *y)
{
    u32 accumulator = 0;
    s32 i;
    u8 *mp;
    u8 *end;
    s32 k;
    s32 j;
    s32 n;
    const u8 *ip;
    const u8 *jp;
    u8 *p;
    u8 c;
    u8 mantissa[64];

    i = x->sig.length + y->sig.length - 1;
    mp = mantissa + i + 1;
    end = mp;
    result->sign = 0;
    for (; i > 0; i--) {
        j = y->sig.length - 1;
        k = i - j - 1;
        if (k < 0) {
            k = 0;
            j = i - 1;
        }
        n = j + 1;
        ip = x->sig.text + k;
        jp = y->sig.text + j;
        if (n > x->sig.length - k) {
            n = x->sig.length - k;
        }
        for (; n > 0; n--) {
            accumulator += *ip * *jp;
            ip++;
            jp--;
        }
        mp--;
        *mp = accumulator % 10;
        accumulator /= 10;
    }
    result->exp = x->exp + y->exp;
    if (accumulator != 0) {
        mp--;
        *mp = accumulator;
        result->exp++;
    }
    for (i = 0; i < 32 && mp < end; i++) {
        result->sig.text[i] = *mp;
        mp++;
    }
    result->sig.length = i;
    if (mp >= end) {
        return;
    }
    c = *mp;
    if (c < 5) {
        return;
    }
    if (c == 5) {
        for (p = mp + 1; p < end; p++) {
            if (*p != 0) {
                goto up;
            }
        }
        if (!(mp[-1] & 1)) {
            return;
        }
    }
up:
    MslDecimal_IncrementDigits(result, result->sig.length);
}
