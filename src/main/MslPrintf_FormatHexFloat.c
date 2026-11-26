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
} Form;

typedef struct {
    char sign;
    u8 pad;
    s16 exp;
    u8 length;
    u8 text[34];
} Dec;

typedef struct { char b[6]; } B6;
typedef struct { char b[5]; } B5;
typedef struct { char b[4]; } B4;

extern const char gMslPrintfHexFloatZeroStorage[6];
extern const char gMslPrintfNegativeUppercaseInfinityStorage[5];
extern const char gMslPrintfNegativeLowercaseInfinityStorage[5];
extern const char gMslPrintfUppercaseInfinity[4];
extern const char gMslPrintfLowercaseInfinity[4];
extern const char gMslPrintfNegativeUppercaseNaNStorage[5];
extern const char gMslPrintfNegativeLowercaseNaNStorage[5];
extern const char gMslPrintfUppercaseNaN[4];
extern const char gMslPrintfLowercaseNaN[4];

extern void __num2dec(Form *form, double x, Dec *dec);
extern double fabs(double x);
extern char *MslPrintf_FormatLong(s32 num, char *buff, Fmt f);

char *MslPrintf_FormatHexFloat(double x, char *buff, Fmt f)
{
    const B6 *sB6;
    u8 sgn;
    u8 *b;
    u8 alt;
    s32 conv;
    char *p;
    s32 i;
    u32 c;
    char *bp;
    s32 n;
    u8 t;
    Fmt ef;
    s32 bit;
    Dec dec;
    Form form;
    const B5 *sB5;
    s32 ex;
    s32 prec;
    const B4 *sB4;
    char *bf;
    double xc;

    xc = x;
    bf = buff;
    prec = f.prec;
    conv = f.conv;
    alt = f.alt;
    sgn = f.sign;
    if (prec > 509) {
        return 0;
    }
    form.style = 0;
    form.digits = 0x20;
    __num2dec(&form, xc, &dec);

    if (fabs(x) == 0.0) {
        p = bf - 6;
        sB6 = (const B6 *)gMslPrintfHexFloatZeroStorage;
        *(B6 *)p = *sB6;
        return p;
    }

    if (dec.text[0] == 'I') {
        if (dec.sign) {
            p = bf - 5;
            if (conv == 'A') { sB5 = (const B5 *)gMslPrintfNegativeUppercaseInfinityStorage; *(B5 *)p = *sB5; } else { sB5 = (const B5 *)gMslPrintfNegativeLowercaseInfinityStorage; *(B5 *)p = *sB5; }
        } else {
            p = bf - 4;
            if (conv == 'A') { sB4 = (const B4 *)gMslPrintfUppercaseInfinity; *(B4 *)p = *sB4; } else { sB4 = (const B4 *)gMslPrintfLowercaseInfinity; *(B4 *)p = *sB4; }
        }
        return p;
    }
    if (dec.text[0] == 'N') {
        if (dec.sign) {
            p = bf - 5;
            if (conv == 'A') { sB5 = (const B5 *)gMslPrintfNegativeUppercaseNaNStorage; *(B5 *)p = *sB5; } else { sB5 = (const B5 *)gMslPrintfNegativeLowercaseNaNStorage; *(B5 *)p = *sB5; }
        } else {
            p = bf - 4;
            if (conv == 'A') { sB4 = (const B4 *)gMslPrintfUppercaseNaN; *(B4 *)p = *sB4; } else { sB4 = (const B4 *)gMslPrintfLowercaseNaN; *(B4 *)p = *sB4; }
        }
        return p;
    }

    ef.just = 1;
    ef.sign = 1;
    ef.hasprec = 0;
    ef.alt = 0;
    ef.len = 0;
    ef.width = 0;
    ef.prec = 1;
    ef.conv = 'd';

    bp = (char *)&x;
    i = 0;
    do {
        char tmp = bp[i];
        bp[i] = bp[7 - i];
        bp[7 - i] = tmp;
        i++;
    } while (i < 4);
    ex = ((u32)((((u8 *)&x)[0] << 25) | (((u8 *)&x)[1] << 17)) >> 21) & 0x7ff;
    p = MslPrintf_FormatLong(ex - 0x3ff, bf, ef);
    if (conv == 'a') {
        *--p = 'p';
    } else {
        *--p = 'P';
    }
    b = (u8 *)&x;
    bit = prec * 4 + 11;
    for (n = prec; n >= 1; n--) {
        if (bit < 64) {
            t = b[bit >> 3] >> (7 - (bit & 7));
            if ((bit & ~7) != ((bit - 4) & ~7)) {
                t |= (b[(bit >> 3) - 1] << 8) >> (7 - (bit & 7));
            }
            t &= 0xf;
            if (t < 10) {
                t += '0';
            } else if (conv == 'a') {
                t += 'a' - 10;
            } else {
                t += 'A' - 10;
            }
        } else {
            t = '0';
        }
        *--p = t;
        bit -= 4;
    }
    if (prec != 0 || alt != 0) {
        *--p = '.';
    }
    p[-1] = '1';
    *(p -= 2) = (conv == 'a') ? 'x' : 'X';
    *--p = '0';
    if (dec.sign) {
        *--p = '-';
    } else if (sgn == 1) {
        *--p = '+';
    } else if (sgn == 2) {
        *--p = ' ';
    }
    return p;
}
