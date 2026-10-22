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

typedef struct { char b[6]; } B6;
typedef struct { char b[5]; } B5;
typedef struct { char b[4]; } B4;

extern const char data_0211bcec[6];
extern const char data_0211bcf4[5];
extern const char data_0211bcfc[5];
extern const char data_0211bd04[4];
extern const char data_0211bd08[4];
extern const char data_0211bd0c[5];
extern const char data_0211bd14[5];
extern const char data_0211bd1c[4];
extern const char data_0211bd20[4];

extern void func_02017918(Form *form, double x, Dec *dec);
extern double func_02016b14(double x);
extern char *func_020123e0(s32 num, char *buff, Fmt f);

char *func_02012928(double x, char *buff, Fmt f)
{
    Dec dec;
    Form form;
    Fmt ef;
    char *p;
    s32 i;
    s32 n;
    s32 bit;
    s32 t;
    u8 *b;
    s32 ex;
    u32 c;

    if (f.prec > 509) {
        return 0;
    }
    form.style = 0;
    form.digits = 0x20;
    func_02017918(&form, x, &dec);

    if (func_02016b14(x) == 0.0) {
        p = buff - 6;
        *(B6 *)p = *(const B6 *)data_0211bcec;
        return p;
    }

    if (dec.text[0] == 'I') {
        if (dec.sign) {
            p = buff - 5;
            if (f.conv == 'A') {
                *(B5 *)p = *(const B5 *)data_0211bcf4;
            } else {
                *(B5 *)p = *(const B5 *)data_0211bcfc;
            }
        } else {
            p = buff - 4;
            if (f.conv == 'A') {
                *(B4 *)p = *(const B4 *)data_0211bd04;
            } else {
                *(B4 *)p = *(const B4 *)data_0211bd08;
            }
        }
        return p;
    }
    if (dec.text[0] == 'N') {
        if (dec.sign) {
            p = buff - 5;
            if (f.conv == 'A') {
                *(B5 *)p = *(const B5 *)data_0211bd0c;
            } else {
                *(B5 *)p = *(const B5 *)data_0211bd14;
            }
        } else {
            p = buff - 4;
            if (f.conv == 'A') {
                *(B4 *)p = *(const B4 *)data_0211bd1c;
            } else {
                *(B4 *)p = *(const B4 *)data_0211bd20;
            }
        }
        return p;
    }

    ef.just = 1;
    ef.sign = 1;
    ef.hasprec = 0;
    ef.alt = 0;
    ef.len = 0;
    ef.conv = 'd';
    ef.width = 0;
    ef.prec = 1;

    b = (u8 *)&x;
    for (i = 0; i < 4; i++) {
        char tmp = b[i];
        b[i] = b[7 - i];
        b[7 - i] = tmp;
    }
    ex = (((b[0] << 25) | (b[1] << 17)) >> 21) & 0x7ff;
    p = func_020123e0(ex - 0x3ff, buff, ef);
    *--p = (f.conv == 'a') ? 'p' : 'P';

    bit = f.prec * 4 + 11;
    for (n = f.prec; n >= 1; n--) {
        if (bit < 64) {
            t = b[bit >> 3] >> (7 - (bit & 7));
            if ((bit & ~7) != ((bit - 4) & ~7)) {
                t |= (b[(bit >> 3) - 1] << 8) >> (7 - (bit & 7));
            }
            t &= 0xf;
            if (t < 10) {
                t += '0';
            } else if (f.conv == 'a') {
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
    if (f.prec != 0 || f.alt != 0) {
        *--p = '.';
    }
    *--p = '1';
    *--p = (f.conv == 'a') ? 'x' : 'X';
    *--p = '0';
    if (dec.sign) {
        *--p = '-';
    } else if (f.sign == 1) {
        *--p = '+';
    } else if (f.sign == 2) {
        *--p = ' ';
    }
    return p;
}
