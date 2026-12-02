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

extern s32 MslDecimal_GetRoundingDirection(decimal *, s32);
extern void MslDecimal_IncrementDigits(decimal *, s32);

void MslDecimal_RoundToDigits(decimal *d, s32 digits)
{
    s32 roundingDirection;

    if (digits <= 0) {
        return;
    }
    if (digits >= d->sig.length) {
        return;
    }
    roundingDirection = MslDecimal_GetRoundingDirection(d, digits);
    d->sig.length = digits;
    if (roundingDirection >= 0) {
        MslDecimal_IncrementDigits(d, digits);
    }
}
