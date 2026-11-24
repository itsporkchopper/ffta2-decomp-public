#include "types.h"

typedef struct {
    u8 sign;
    u8 pad;
    s16 exp;
    u8 length;
    char text[36];
} Dec;

void MslDecimal_RoundAsciiDigits(Dec *dec, s32 new_length)
{
    char c;
    char *p;
    s32 carry;
    char *t;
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
    t = dec->text;
    p = t + new_length + 1;
    c = *--p - '0';
    if (c == 5) {
        char *q = t + len;
        do {
            q--;
        } while (q > p && *q == '0');
        if (q == p) {
            carry = p[-1] & 1;
        } else {
            carry = 1;
        }
    } else {
        carry = c > 5;
    }
    if (new_length != 0) {
        do {
            c = *--p - '0' + carry;
            carry = c > 9;
            if (carry != 0 || c == 0) {
                new_length--;
            } else {
                *p = c + '0';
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
