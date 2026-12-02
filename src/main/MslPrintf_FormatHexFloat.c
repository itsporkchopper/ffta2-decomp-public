#pragma opt_strength_reduction off
#pragma opt_propagation off
#include "types.h"

typedef struct Fmt {
    u8 just;
    u8 sign;
    u8 hasprec;
    u8 alt;
    u8 len;
    u8 conv;
    u8 pad[2];
    s32 width;
    s32 prec;
} Fmt;

typedef struct {
    u8 style;
    u8 pad;
    s16 digits;
} DecimalForm;

typedef struct {
    char sign;
    u8 pad;
    s16 exp;
    u8 length;
    u8 text[34];
} Decimal;

typedef struct { char b[6]; } CharArray6;
typedef struct { char b[5]; } CharArray5;
typedef struct { char b[4]; } CharArray4;

extern const char gMslPrintfHexFloatZeroStorage[6];
extern const char gMslPrintfNegativeUppercaseInfinityStorage[5];
extern const char gMslPrintfNegativeLowercaseInfinityStorage[5];
extern const char gMslPrintfUppercaseInfinity[4];
extern const char gMslPrintfLowercaseInfinity[4];
extern const char gMslPrintfNegativeUppercaseNaNStorage[5];
extern const char gMslPrintfNegativeLowercaseNaNStorage[5];
extern const char gMslPrintfUppercaseNaN[4];
extern const char gMslPrintfLowercaseNaN[4];

extern void __num2dec(DecimalForm *form, double x, Decimal *dec);
extern double fabs(double x);
extern char *MslPrintf_FormatLong(s32 num, char *buff, Fmt f);

char *MslPrintf_FormatHexFloat(double x, char *buff, Fmt f)
{
    const CharArray6 *zeroText;
    u8 signMode;
    u8 *valueBytes;
    u8 alternateForm;
    s32 conversionChar;
    char *textStart;
    s32 i;
    u32 c;
    char *swapBytes;
    s32 digitsLeft;
    u8 digitChar;
    Fmt exponentFormat;
    s32 bitIndex;
    Decimal decimalValue;
    DecimalForm decimalForm;
    const CharArray5 *negativeSpecialText;
    s32 biasedExponent;
    s32 precision;
    const CharArray4 *positiveSpecialText;
    char *bufferEnd;
    double valueCopy;

    valueCopy = x;
    bufferEnd = buff;
    precision = f.prec;
    conversionChar = f.conv;
    alternateForm = f.alt;
    signMode = f.sign;
    if (precision > 509) {
        return 0;
    }
    decimalForm.style = 0;
    decimalForm.digits = 0x20;
    __num2dec(&decimalForm, valueCopy, &decimalValue);

    if (fabs(x) == 0.0) {
        textStart = bufferEnd - 6;
        zeroText = (const CharArray6 *)gMslPrintfHexFloatZeroStorage;
        *(CharArray6 *)textStart = *zeroText;
        return textStart;
    }

    if (decimalValue.text[0] == 'I') {
        if (decimalValue.sign) {
            textStart = bufferEnd - 5;
            if (conversionChar == 'A') { negativeSpecialText = (const CharArray5 *)gMslPrintfNegativeUppercaseInfinityStorage; *(CharArray5 *)textStart = *negativeSpecialText; } else { negativeSpecialText = (const CharArray5 *)gMslPrintfNegativeLowercaseInfinityStorage; *(CharArray5 *)textStart = *negativeSpecialText; }
        } else {
            textStart = bufferEnd - 4;
            if (conversionChar == 'A') { positiveSpecialText = (const CharArray4 *)gMslPrintfUppercaseInfinity; *(CharArray4 *)textStart = *positiveSpecialText; } else { positiveSpecialText = (const CharArray4 *)gMslPrintfLowercaseInfinity; *(CharArray4 *)textStart = *positiveSpecialText; }
        }
        return textStart;
    }
    if (decimalValue.text[0] == 'N') {
        if (decimalValue.sign) {
            textStart = bufferEnd - 5;
            if (conversionChar == 'A') { negativeSpecialText = (const CharArray5 *)gMslPrintfNegativeUppercaseNaNStorage; *(CharArray5 *)textStart = *negativeSpecialText; } else { negativeSpecialText = (const CharArray5 *)gMslPrintfNegativeLowercaseNaNStorage; *(CharArray5 *)textStart = *negativeSpecialText; }
        } else {
            textStart = bufferEnd - 4;
            if (conversionChar == 'A') { positiveSpecialText = (const CharArray4 *)gMslPrintfUppercaseNaN; *(CharArray4 *)textStart = *positiveSpecialText; } else { positiveSpecialText = (const CharArray4 *)gMslPrintfLowercaseNaN; *(CharArray4 *)textStart = *positiveSpecialText; }
        }
        return textStart;
    }

    exponentFormat.just = 1;
    exponentFormat.sign = 1;
    exponentFormat.hasprec = 0;
    exponentFormat.alt = 0;
    exponentFormat.len = 0;
    exponentFormat.width = 0;
    exponentFormat.prec = 1;
    exponentFormat.conv = 'd';

    swapBytes = (char *)&x;
    i = 0;
    do {
        char swapTemp = swapBytes[i];
        swapBytes[i] = swapBytes[7 - i];
        swapBytes[7 - i] = swapTemp;
        i++;
    } while (i < 4);
    biasedExponent = ((u32)((((u8 *)&x)[0] << 25) | (((u8 *)&x)[1] << 17)) >> 21) & 0x7ff;
    textStart = MslPrintf_FormatLong(biasedExponent - 0x3ff, bufferEnd, exponentFormat);
    if (conversionChar == 'a') {
        *--textStart = 'p';
    } else {
        *--textStart = 'P';
    }
    valueBytes = (u8 *)&x;
    bitIndex = precision * 4 + 11;
    for (digitsLeft = precision; digitsLeft >= 1; digitsLeft--) {
        if (bitIndex < 64) {
            digitChar = valueBytes[bitIndex >> 3] >> (7 - (bitIndex & 7));
            if ((bitIndex & ~7) != ((bitIndex - 4) & ~7)) {
                digitChar |= (valueBytes[(bitIndex >> 3) - 1] << 8) >> (7 - (bitIndex & 7));
            }
            digitChar &= 0xf;
            if (digitChar < 10) {
                digitChar += '0';
            } else if (conversionChar == 'a') {
                digitChar += 'a' - 10;
            } else {
                digitChar += 'A' - 10;
            }
        } else {
            digitChar = '0';
        }
        *--textStart = digitChar;
        bitIndex -= 4;
    }
    if (precision != 0 || alternateForm != 0) {
        *--textStart = '.';
    }
    textStart[-1] = '1';
    *(textStart -= 2) = (conversionChar == 'a') ? 'x' : 'X';
    *--textStart = '0';
    if (decimalValue.sign) {
        *--textStart = '-';
    } else if (signMode == 1) {
        *--textStart = '+';
    } else if (signMode == 2) {
        *--textStart = ' ';
    }
    return textStart;
}
