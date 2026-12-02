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
    u8 *firstDigit, *lastDigit;
    u8 swapDigit;

    result->sign = 0;
    result->sig.length = 0;
    if (val != 0) {
        do {
            result->sig.text[result->sig.length++] = val % 10;
            val /= 10;
        } while (val != 0);
    }
    firstDigit = result->sig.text;
    lastDigit = firstDigit + result->sig.length - 1;
    while (firstDigit < lastDigit) {
        swapDigit = *firstDigit;
        *firstDigit++ = *lastDigit;
        *lastDigit-- = swapDigit;
    }
    result->exp = result->sig.length - 1;
}
