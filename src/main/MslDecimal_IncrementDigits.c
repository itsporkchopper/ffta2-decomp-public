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
    u8 *digitCursor = d->sig.text + digits;
    u8 digit;

    digitCursor--;
    for (;;) {
        digit = *digitCursor;
        if (digit < 9) {
            *digitCursor = digit + 1;
            break;
        }
        if (digitCursor == d->sig.text) {
            *digitCursor = 1;
            d->exp++;
            break;
        }
        *digitCursor-- = 0;
    }
}
