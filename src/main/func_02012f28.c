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

extern const u16 data_02119474[];
extern const char data_0211bcf4[5];
extern const char data_0211bcfc[5];
extern const char data_0211bd04[4];
extern const char data_0211bd08[4];
extern const char data_0211bd0c[5];
extern const char data_0211bd14[5];
extern const char data_0211bd1c[4];
extern const char data_0211bd20[4];

extern void func_02017918(Form *form, double x, Dec *dec);
extern void func_02012e04(Dec *dec, s32 new_length);

static inline int ISUPPER(int c)
{
    return (c < 0 || c >= 128) ? 0 : (data_02119474[c] & 0x200);
}

char *func_02012f28(double x, char *buff, Fmt f)
{
    Dec dec;
    Form form;
    char *p;
    char *q;
    s32 n;
    s32 digits;
    s32 sign;
    s32 frac;
    s32 intd;
    s32 t;
    s32 i1;
    s32 i2;
    s32 i3;

    if (f.prec > 509) {
        return 0;
    }
    form.style = 0;
    form.digits = 0x20;
    func_02017918(&form, x, &dec);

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
            if (ISUPPER(f.conv)) {
                *(B5 *)p = *(const B5 *)data_0211bcf4;
            } else {
                *(B5 *)p = *(const B5 *)data_0211bcfc;
            }
        } else {
            p = buff - 4;
            if (ISUPPER(f.conv)) {
                *(B4 *)p = *(const B4 *)data_0211bd04;
            } else {
                *(B4 *)p = *(const B4 *)data_0211bd08;
            }
        }
        return p;
    case 'N':
        if (dec.sign) {
            p = buff - 5;
            if (ISUPPER(f.conv)) {
                *(B5 *)p = *(const B5 *)data_0211bd0c;
            } else {
                *(B5 *)p = *(const B5 *)data_0211bd14;
            }
        } else {
            p = buff - 4;
            if (ISUPPER(f.conv)) {
                *(B4 *)p = *(const B4 *)data_0211bd1c;
            } else {
                *(B4 *)p = *(const B4 *)data_0211bd20;
            }
        }
        return p;
    }

    dec.exp += dec.length - 1;
    p = buff;
    *--p = 0;

    switch (f.conv) {
    case 'g':
    case 'G':
        if (dec.length > f.prec) {
            func_02012e04(&dec, f.prec);
        }
        if (dec.exp < -4 || dec.exp >= f.prec) {
            if (f.alt) {
                f.prec--;
            } else {
                f.prec = dec.length - 1;
            }
            if (f.conv == 'g') {
                f.conv = 'e';
            } else {
                f.conv = 'E';
            }
            goto e_format;
        }
        if (f.alt) {
            f.prec -= dec.exp + 1;
        } else {
            if ((f.prec = dec.length - (dec.exp + 1)) < 0) {
                f.prec = 0;
            }
        }
        goto f_format;
    case 'e':
    case 'E':
    e_format:
        if (dec.length > f.prec + 1) {
            func_02012e04(&dec, f.prec + 1);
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
        *--p = sign;
        *--p = f.conv;
        if (buff - p + f.prec > 509) {
            return 0;
        }
        if (dec.length < f.prec + 1) {
            for (n = f.prec + 1 - dec.length + 1; --n;) {
                *--p = '0';
            }
        }
        q = (char *)dec.text + dec.length;
        for (n = dec.length; --n;) {
            *--p = *--q;
        }
        if (f.prec || f.alt) {
            *--p = '.';
        }
        *--p = dec.text[0];
        if (dec.sign) {
            *--p = '-';
        } else if (f.sign == 1) {
            *--p = '+';
        } else if (f.sign == 2) {
            *--p = ' ';
        }
        break;
    case 'f':
    case 'F':
    f_format:
        if ((frac = dec.length - dec.exp - 1) < 0) {
            frac = 0;
        }
        if (frac > f.prec) {
            func_02012e04(&dec, dec.length - (frac - f.prec));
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
        t = f.prec - frac;
        for (i1 = 0; i1 < t; i1++) {
            *--p = '0';
        }
        for (i2 = 0; i2 < frac && i2 < dec.length; i2++) {
            *--p = *--q;
        }
        for (; i2 < frac; i2++) {
            *--p = '0';
        }
        if (f.prec || f.alt) {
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
        } else if (f.sign == 1) {
            *--p = '+';
        } else if (f.sign == 2) {
            *--p = ' ';
        }
        break;
    }
    return p;
}
