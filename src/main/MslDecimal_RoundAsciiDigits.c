#include "types.h"

typedef struct {
    u8 sign;
    u8 pad;
    s16 exp;
    u8 length;
    char text[36];
} DecimalAsciiView;

void MslDecimal_RoundAsciiDigits(DecimalAsciiView *dec, s32 new_length)
{
    char digit;
    char *digitCursor;
    s32 carry;
    char *text;
    s32 len;

    if (new_length < 0) {
zero:
        dec->exp = 0;
        dec->length = 1;
        dec->text[0] = '0';
        return;
    }
    len = dec->length;
    if (new_length >= len) {
        return;
    }
    text = dec->text;
    digitCursor = text + new_length + 1;
    digit = *--digitCursor - '0';
    if (digit == 5) {
        char *tailCursor = text + len;
        do {
            tailCursor--;
        } while (tailCursor > digitCursor && *tailCursor == '0');
        if (tailCursor == digitCursor) {
            carry = digitCursor[-1] & 1;
        } else {
            carry = 1;
        }
    } else {
        carry = digit > 5;
    }
    if (new_length != 0) {
        do {
            digit = *--digitCursor - '0' + carry;
            carry = digit > 9;
            if (carry != 0 || digit == 0) {
                new_length--;
            } else {
                *digitCursor = digit + '0';
                break;
            }
        } while (new_length != 0);
    }
    if (carry != 0) {
        dec->exp++;
        dec->length = 1;
        dec->text[0] = '1';
        return;
    }
    if (new_length == 0) {
        goto zero;
    }
    dec->length = new_length;
}
