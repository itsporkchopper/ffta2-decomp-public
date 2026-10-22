#include "types.h"

typedef struct {
    u8 sign;
    u8 pad;
    s16 exp;
    u8 length;
    char text[36];
} Dec;

void func_02012e04(Dec *dec, s32 new_length)
{
    char c;
    char *p;
    s32 carry;

    if (new_length < 0) {
        goto zero;
    }
    if (new_length >= dec->length) {
        return;
    }
    p = dec->text + new_length;
    c = *p - '0';
    if (c == 5) {
        char *q = dec->text + dec->length;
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
    return;
zero:
    dec->exp = 0;
    dec->length = 1;
    dec->text[0] = '0';
}
