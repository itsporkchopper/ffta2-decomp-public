#include "types.h"

typedef struct {
    s8 sign;
    s8 unused;
    s16 exp;
    struct {
        u8 length;
        u8 text[32];
    } sig;
} decimal;

extern void __str2dec(decimal *, const char *, s16);
extern void MslDecimal_MultiplySignificands(decimal *, const decimal *, const decimal *);
extern const char data_0211bd30[];
extern const char data_0211bd60[];
extern const char gMslDecimalTwoToNegative32Digits[];
extern const char data_0211bda0[];
extern const char data_0211bdb0[];
extern const char data_0211bdb8[];
extern const char data_0211bdc0[];
extern const char data_0211bdc8[];
extern const char gMslDecimalTwoToNegative4Digits[];
extern const char gMslDecimalTwoToNegative3Digits[];
extern const char data_0211bdd8[];
extern const char data_0211bddc[];
extern const char data_0211bde0[];
extern const char data_0211bde4[];
extern const char data_0211bde8[];
extern const char data_0211bdec[];
extern const char data_0211bdf0[];
extern const char data_0211bdf4[];
extern const char data_0211bdf8[];
extern const char gMslDecimalTwoTo7Digits[];
extern const char gMslDecimalTwoTo8Digits[];

void MslDecimal_ConvertPowerOfTwo(decimal *result, s32 n)
{
    decimal d1;
    decimal d2;

    switch (n) {
    case -64:
        __str2dec(result, data_0211bd30, -20);
        return;
    case -53:
        __str2dec(result, data_0211bd60, -16);
        return;
    case -32:
        __str2dec(result, gMslDecimalTwoToNegative32Digits, -10);
        return;
    case -16:
        __str2dec(result, data_0211bda0, -5);
        return;
    case -8:
        __str2dec(result, data_0211bdb0, -3);
        return;
    case -7:
        __str2dec(result, data_0211bdb8, -3);
        return;
    case -6:
        __str2dec(result, data_0211bdc0, -2);
        return;
    case -5:
        __str2dec(result, data_0211bdc8, -2);
        return;
    case -4:
        __str2dec(result, gMslDecimalTwoToNegative4Digits, -2);
        return;
    case -3:
        __str2dec(result, gMslDecimalTwoToNegative3Digits, -1);
        return;
    case -2:
        __str2dec(result, data_0211bdd8, -1);
        return;
    case -1:
        __str2dec(result, data_0211bddc, -1);
        return;
    case 0:
        __str2dec(result, data_0211bde0, 0);
        return;
    case 1:
        __str2dec(result, data_0211bde4, 0);
        return;
    case 2:
        __str2dec(result, data_0211bde8, 0);
        return;
    case 3:
        __str2dec(result, data_0211bdec, 0);
        return;
    case 4:
        __str2dec(result, data_0211bdf0, 1);
        return;
    case 5:
        __str2dec(result, data_0211bdf4, 1);
        return;
    case 6:
        __str2dec(result, data_0211bdf8, 1);
        return;
    case 7:
        __str2dec(result, gMslDecimalTwoTo7Digits, 2);
        return;
    case 8:
        __str2dec(result, gMslDecimalTwoTo8Digits, 2);
        return;
    default:
        MslDecimal_ConvertPowerOfTwo(&d1, (s32)(n + ((n & 0x80000000) >> 31)) >> 1);
        MslDecimal_MultiplySignificands(result, &d1, &d1);
        if (n & 1) {
            d2 = *result;
            if (n > 0) {
                __str2dec(&d1, data_0211bde4, 0);
            } else {
                __str2dec(&d1, data_0211bddc, -1);
            }
            MslDecimal_MultiplySignificands(result, &d2, &d1);
        }
        return;
    }
}
