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
} Form;

typedef struct {
    char sign;
    u8 pad;
    s16 exp;
    u8 length;
    u8 text[32];
} Dec;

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

extern void __num2dec(Form *form, double x, Dec *dec);
extern void MslDecimal_RoundAsciiDigits(Dec *dec, s32 new_length);

#define ISUPPER(c) (((c) < 0 || (c) >= 128) ? 0 : (gMslCharacterClasses[c] & 0x200))

char *MslPrintf_FormatDecimalFloat(double x, char *buff, Fmt f)
{
    Dec dec;
    u8 sgn;
    u8 alt;
    s32 conv;
    s32 prec;
    const B5 *sB5;
    const B4 *sB4;
    Form form;
    char *q;
    s32 n;
    s32 i2;
    char *p;
    s32 sign;
    s32 t;
    s32 lim;
    s32 i3;
    s32 intd;
    s32 frac;
    s32 i1;
    s32 digits;

    prec = f.prec;
    conv = f.conv;
    alt = f.alt;
    sgn = f.sign;
    if (prec > 509) {
        return 0;
    }
    form.style = 0;
    form.digits = 0x20;
    __num2dec(&form, x, &dec);

    p = (char *)dec.text + dec.length;
    while (dec.length > 1 && *--p == '0') {
        dec.length--;
        dec.exp++;
    }

    switch (dec.text[0]) {
    case '0':
        dec.exp = 0;
        break;
    case 'I':
        if (x < 0.0) {
            p = buff - 5;
            if (ISUPPER(conv)) { sB5 = (const B5 *)gMslPrintfNegativeUppercaseInfinityStorage; *(B5 *)p = *sB5; } else { sB5 = (const B5 *)gMslPrintfNegativeLowercaseInfinityStorage; *(B5 *)p = *sB5; }
        } else {
            p = buff - 4;
            if (ISUPPER(conv)) { sB4 = (const B4 *)gMslPrintfUppercaseInfinity; *(B4 *)p = *sB4; } else { sB4 = (const B4 *)gMslPrintfLowercaseInfinity; *(B4 *)p = *sB4; }
        }
        return p;
    case 'N':
        if (dec.sign) {
            p = buff - 5;
            if (ISUPPER(conv)) { sB5 = (const B5 *)gMslPrintfNegativeUppercaseNaNStorage; *(B5 *)p = *sB5; } else { sB5 = (const B5 *)gMslPrintfNegativeLowercaseNaNStorage; *(B5 *)p = *sB5; }
        } else {
            p = buff - 4;
            if (ISUPPER(conv)) { sB4 = (const B4 *)gMslPrintfUppercaseNaN; *(B4 *)p = *sB4; } else { sB4 = (const B4 *)gMslPrintfLowercaseNaN; *(B4 *)p = *sB4; }
        }
        return p;
    }

    dec.exp += dec.length - 1;
    p = buff;
    *--p = 0;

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
        sign = '+';
        if (n < 0) {
            n = -n;
            sign = '-';
        }
        for (digits = 0; n || digits < 2; ++digits) {
            *--p = n % 10 + '0';
            n /= 10;
        }
        p[-1] = sign;
        *(p -= 2) = conv;
        if (buff - p + prec > 509) {
            return 0;
        }
        if (dec.length < prec + 1) {
            for (n = prec + 1 - dec.length + 1; --n;) {
                *--p = '0';
            }
        }
        q = (char *)dec.text + dec.length;
        for (n = dec.length; --n;) {
            *--p = *--q;
        }
        if (prec || alt) {
            *--p = '.';
        }
        *--p = dec.text[0];
        if (dec.sign) {
            *--p = '-';
        } else if (sgn == 1) {
            *--p = '+';
        } else if (sgn == 2) {
            *--p = ' ';
        }
        break;
    case 'f':
    case 'F':
    f_format:
        if ((frac = dec.length - dec.exp - 1) < 0) {
            frac = 0;
        }
        if (frac > prec) {
            MslDecimal_RoundAsciiDigits(&dec, dec.length - (frac - prec));
            if ((frac = dec.length - dec.exp - 1) < 0) {
                frac = 0;
            }
        }
        if ((intd = dec.exp + 1) < 0) {
            intd = 0;
        }
        t = intd + frac;
        if (t > 509) {
            return 0;
        }
        q = (char *)dec.text + dec.length;
        lim = prec - frac;
        for (i1 = 0; i1 < lim; i1++) {
            *--p = '0';
        }
        for (i2 = 0; i2 < frac && i2 < dec.length; i2++) {
            *--p = *--q;
        }
        for (; i2 < frac; i2++) {
            *--p = '0';
        }
        if (prec || alt) {
            *--p = '.';
        }
        if (intd) {
            for (i3 = 0; i3 < intd - dec.length; i3++) {
                *--p = '0';
            }
            for (; i3 < intd; i3++) {
                *--p = *--q;
            }
        } else {
            *--p = '0';
        }
        if (dec.sign) {
            *--p = '-';
        } else if (sgn == 1) {
            *--p = '+';
        } else if (sgn == 2) {
            *--p = ' ';
        }
        break;
    }
    return p;
}
