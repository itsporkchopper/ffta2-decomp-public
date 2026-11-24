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

void MslDecimal_ConvertUnsigned64(decimal *result, u64 val)
{
    u8 *p, *q;
    u8 c;

    result->sign = 0;
    result->sig.length = 0;
    if (val != 0) {
        do {
            result->sig.text[result->sig.length++] = val % 10;
            val /= 10;
        } while (val != 0);
    }
    p = result->sig.text;
    q = p + result->sig.length - 1;
    while (p < q) {
        c = *p;
        *p++ = *q;
        *q-- = c;
    }
    result->exp = result->sig.length - 1;
}
