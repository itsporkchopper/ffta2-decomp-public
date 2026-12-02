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

s32 MslDecimal_GetRoundingDirection(const decimal *d, s32 digits)
{
    const u8 *digitCursor = d->sig.text + digits;
    const u8 *textEnd;

    if (*digitCursor > 5) {
        return 1;
    }
    if (*digitCursor < 5) {
        return -1;
    }
    textEnd = &d->sig.text[d->sig.length];
    for (digitCursor++; digitCursor < textEnd; digitCursor++) {
        if (*digitCursor != 0) {
            return 1;
        }
    }
    return (*(d->sig.text + (digits - 1)) & 1) ? 1 : -1;
}
