#pragma opt_propagation off
#include "types.h"

typedef struct MslPrintfFormatSpec {
    u8 just;
    u8 sign;
    u8 hasprec;
    u8 alt;
    u8 len;
    u8 conv;
    u8 pad[2];
    s32 width;
    s32 prec;
} MslPrintfFormatSpec;

typedef struct {
    u8 style;
    u8 pad;
    s16 digits;
} MslDecimalForm;

typedef struct {
    char sign;
    u8 pad;
    s16 exp;
    u8 length;
    u8 text[32];
} MslDecimal;

typedef struct { char b[5]; } B5;
typedef struct { char b[4]; } B4;

extern const u16 gMslCharacterClasses[];
extern const char gMslPrintfNegativeUppercaseInfinityStorage[5];
extern const char gMslPrintfNegativeLowercaseInfinityStorage[5];
extern const char gMslPrintfUppercaseInfinity[4];
extern const char gMslPrintfLowercaseInfinity[4];
extern const char gMslPrintfNegativeUppercaseNaNStorage[5];
extern const char gMslPrintfNegativeLowercaseNaNStorage[5];
extern const char gMslPrintfUppercaseNaN[4];
extern const char gMslPrintfLowercaseNaN[4];

extern void __num2dec(MslDecimalForm *form, double x, MslDecimal *dec);
extern void MslDecimal_RoundAsciiDigits(MslDecimal *dec, s32 new_length);

#define ISUPPER(c) (((c) < 0 || (c) >= 128) ? 0 : (gMslCharacterClasses[c] & 0x200))

char *MslPrintf_FormatDecimalFloat(double value, char *bufferEnd, MslPrintfFormatSpec spec)
{
    MslDecimal dec;
    u8 signMode;
    u8 alt;
    s32 conv;
    s32 prec;
    const B5 *sB5;
    const B4 *sB4;
    MslDecimalForm form;
    char *digitCursor;
    s32 n;
    s32 i2;
    char *writeCursor;
    s32 exponentSign;
    s32 totalDigits;
    s32 trailingZeroCount;
    s32 i3;
    s32 integerDigitCount;
    s32 fractionDigitCount;
    s32 i1;
    s32 exponentDigitCount;

    prec = spec.prec;
    conv = spec.conv;
    alt = spec.alt;
    signMode = spec.sign;
    if (prec > 509) {
        return 0;
    }
    form.style = 0;
    form.digits = 0x20;
    __num2dec(&form, value, &dec);

    writeCursor = (char *)dec.text + dec.length;
    while (dec.length > 1 && *--writeCursor == '0') {
        dec.length--;
        dec.exp++;
    }

    switch (dec.text[0]) {
    case '0':
        dec.exp = 0;
        break;
    case 'I':
        if (value < 0.0) {
            writeCursor = bufferEnd - 5;
            if (ISUPPER(conv)) { sB5 = (const B5 *)gMslPrintfNegativeUppercaseInfinityStorage; *(B5 *)writeCursor = *sB5; } else { sB5 = (const B5 *)gMslPrintfNegativeLowercaseInfinityStorage; *(B5 *)writeCursor = *sB5; }
        } else {
            writeCursor = bufferEnd - 4;
            if (ISUPPER(conv)) { sB4 = (const B4 *)gMslPrintfUppercaseInfinity; *(B4 *)writeCursor = *sB4; } else { sB4 = (const B4 *)gMslPrintfLowercaseInfinity; *(B4 *)writeCursor = *sB4; }
        }
        return writeCursor;
    case 'N':
        if (dec.sign) {
            writeCursor = bufferEnd - 5;
            if (ISUPPER(conv)) { sB5 = (const B5 *)gMslPrintfNegativeUppercaseNaNStorage; *(B5 *)writeCursor = *sB5; } else { sB5 = (const B5 *)gMslPrintfNegativeLowercaseNaNStorage; *(B5 *)writeCursor = *sB5; }
        } else {
            writeCursor = bufferEnd - 4;
            if (ISUPPER(conv)) { sB4 = (const B4 *)gMslPrintfUppercaseNaN; *(B4 *)writeCursor = *sB4; } else { sB4 = (const B4 *)gMslPrintfLowercaseNaN; *(B4 *)writeCursor = *sB4; }
        }
        return writeCursor;
    }

    dec.exp += dec.length - 1;
    writeCursor = bufferEnd;
    *--writeCursor = 0;

    switch (conv) {
    case 'g':
    case 'G':
        if (dec.length > prec) {
            MslDecimal_RoundAsciiDigits(&dec, prec);
        }
        if (dec.exp < -4 || dec.exp >= prec) {
            if (alt) {
                prec--;
            } else {
                prec = dec.length - 1;
            }
            if (conv == 'g') {
                conv = 'e';
            } else {
                conv = 'E';
            }
            goto e_format;
        }
        if (alt) {
            prec -= dec.exp + 1;
        } else {
            if ((prec = dec.length - (dec.exp + 1)) < 0) {
                prec = 0;
            }
        }
        goto f_format;
    case 'e':
    case 'E':
    e_format:
        if (dec.length > prec + 1) {
            MslDecimal_RoundAsciiDigits(&dec, prec + 1);
        }
        n = dec.exp;
        exponentSign = '+';
        if (n < 0) {
            n = -n;
            exponentSign = '-';
        }
        for (exponentDigitCount = 0; n || exponentDigitCount < 2; ++exponentDigitCount) {
            *--writeCursor = n % 10 + '0';
            n /= 10;
        }
        writeCursor[-1] = exponentSign;
        *(writeCursor -= 2) = conv;
        if (bufferEnd - writeCursor + prec > 509) {
            return 0;
        }
        if (dec.length < prec + 1) {
            for (n = prec + 1 - dec.length + 1; --n;) {
                *--writeCursor = '0';
            }
        }
        digitCursor = (char *)dec.text + dec.length;
        for (n = dec.length; --n;) {
            *--writeCursor = *--digitCursor;
        }
        if (prec || alt) {
            *--writeCursor = '.';
        }
        *--writeCursor = dec.text[0];
        if (dec.sign) {
            *--writeCursor = '-';
        } else if (signMode == 1) {
            *--writeCursor = '+';
        } else if (signMode == 2) {
            *--writeCursor = ' ';
        }
        break;
    case 'f':
    case 'F':
    f_format:
        if ((fractionDigitCount = dec.length - dec.exp - 1) < 0) {
            fractionDigitCount = 0;
        }
        if (fractionDigitCount > prec) {
            MslDecimal_RoundAsciiDigits(&dec, dec.length - (fractionDigitCount - prec));
            if ((fractionDigitCount = dec.length - dec.exp - 1) < 0) {
                fractionDigitCount = 0;
            }
        }
        if ((integerDigitCount = dec.exp + 1) < 0) {
            integerDigitCount = 0;
        }
        totalDigits = integerDigitCount + fractionDigitCount;
        if (totalDigits > 509) {
            return 0;
        }
        digitCursor = (char *)dec.text + dec.length;
        trailingZeroCount = prec - fractionDigitCount;
        for (i1 = 0; i1 < trailingZeroCount; i1++) {
            *--writeCursor = '0';
        }
        for (i2 = 0; i2 < fractionDigitCount && i2 < dec.length; i2++) {
            *--writeCursor = *--digitCursor;
        }
        for (; i2 < fractionDigitCount; i2++) {
            *--writeCursor = '0';
        }
        if (prec || alt) {
            *--writeCursor = '.';
        }
        if (integerDigitCount) {
            for (i3 = 0; i3 < integerDigitCount - dec.length; i3++) {
                *--writeCursor = '0';
            }
            for (; i3 < integerDigitCount; i3++) {
                *--writeCursor = *--digitCursor;
            }
        } else {
            *--writeCursor = '0';
        }
        if (dec.sign) {
            *--writeCursor = '-';
        } else if (signMode == 1) {
            *--writeCursor = '+';
        } else if (signMode == 2) {
            *--writeCursor = ' ';
        }
        break;
    }
    return writeCursor;
}
