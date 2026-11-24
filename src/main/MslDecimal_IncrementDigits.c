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

void MslDecimal_IncrementDigits(decimal *d, s32 digits)
{
    u8 *b = d->sig.text + digits;
    u8 c;

    b--;
    for (;;) {
        c = *b;
        if (c < 9) {
            *b = c + 1;
            break;
        }
        if (b == d->sig.text) {
            *b = 1;
            d->exp++;
            break;
        }
        *b-- = 0;
    }
}
