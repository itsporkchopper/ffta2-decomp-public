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
extern char gMslDecimalTwoToNegative64DigitsStorage[46];
extern char gMslDecimalTwoToNegative53DigitsStorage[39];
extern char gMslDecimalTwoToNegative32Digits[24];
extern char gMslDecimalTwoToNegative16DigitsStorage[13];
extern char gMslDecimalTwoToNegative8DigitsStorage[7];
extern char gMslDecimalTwoToNegative7DigitsStorage[6];
extern char gMslDecimalTwoToNegative6DigitsStorage[6];
extern char gMslDecimalTwoToNegative5DigitsStorage[5];
extern char gMslDecimalTwoToNegative4Digits[4];
extern char gMslDecimalTwoToNegative3Digits[4];
extern char gMslDecimalTwoToNegative2DigitsStorage[3];
extern char gMslDecimalTwoToNegative1DigitsStorage[2];
extern char gMslDecimalTwoTo0DigitsStorage[2];
extern char gMslDecimalTwoTo1DigitsStorage[2];
extern char gMslDecimalTwoTo2Digits[2];
extern char gMslDecimalTwoTo3Digits[2];
extern char gMslDecimalTwoTo4Digits[3];
extern char gMslDecimalTwoTo5Digits[3];
extern char gMslDecimalTwoTo6Digits[3];
extern char gMslDecimalTwoTo7Digits[4];
extern char gMslDecimalTwoTo8Digits[4];

void MslDecimal_ConvertPowerOfTwo(decimal *result, s32 n)
{
    decimal d1;
    decimal d2;

    switch (n) {
    case -64:
        __str2dec(result, gMslDecimalTwoToNegative64DigitsStorage, -20);
        return;
    case -53:
        __str2dec(result, gMslDecimalTwoToNegative53DigitsStorage, -16);
        return;
    case -32:
        __str2dec(result, gMslDecimalTwoToNegative32Digits, -10);
        return;
    case -16:
        __str2dec(result, gMslDecimalTwoToNegative16DigitsStorage, -5);
        return;
    case -8:
        __str2dec(result, gMslDecimalTwoToNegative8DigitsStorage, -3);
        return;
    case -7:
        __str2dec(result, gMslDecimalTwoToNegative7DigitsStorage, -3);
        return;
    case -6:
        __str2dec(result, gMslDecimalTwoToNegative6DigitsStorage, -2);
        return;
    case -5:
        __str2dec(result, gMslDecimalTwoToNegative5DigitsStorage, -2);
        return;
    case -4:
        __str2dec(result, gMslDecimalTwoToNegative4Digits, -2);
        return;
    case -3:
        __str2dec(result, gMslDecimalTwoToNegative3Digits, -1);
        return;
    case -2:
        __str2dec(result, gMslDecimalTwoToNegative2DigitsStorage, -1);
        return;
    case -1:
        __str2dec(result, gMslDecimalTwoToNegative1DigitsStorage, -1);
        return;
    case 0:
        __str2dec(result, gMslDecimalTwoTo0DigitsStorage, 0);
        return;
    case 1:
        __str2dec(result, gMslDecimalTwoTo1DigitsStorage, 0);
        return;
    case 2:
        __str2dec(result, gMslDecimalTwoTo2Digits, 0);
        return;
    case 3:
        __str2dec(result, gMslDecimalTwoTo3Digits, 0);
        return;
    case 4:
        __str2dec(result, gMslDecimalTwoTo4Digits, 1);
        return;
    case 5:
        __str2dec(result, gMslDecimalTwoTo5Digits, 1);
        return;
    case 6:
        __str2dec(result, gMslDecimalTwoTo6Digits, 1);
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
                __str2dec(&d1, gMslDecimalTwoTo1DigitsStorage, 0);
            } else {
                __str2dec(&d1, gMslDecimalTwoToNegative1DigitsStorage, -1);
            }
            MslDecimal_MultiplySignificands(result, &d2, &d1);
        }
        return;
    }
}
