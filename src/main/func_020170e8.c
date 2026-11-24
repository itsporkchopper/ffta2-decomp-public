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

extern s32 func_0201702c(decimal *, s32);
extern void MslDecimal_IncrementDigits(decimal *, s32);

void func_020170e8(decimal *d, s32 digits)
{
    s32 r;

    if (digits <= 0) {
        return;
    }
    if (digits >= d->sig.length) {
        return;
    }
    r = func_0201702c(d, digits);
    d->sig.length = digits;
    if (r >= 0) {
        MslDecimal_IncrementDigits(d, digits);
    }
}
