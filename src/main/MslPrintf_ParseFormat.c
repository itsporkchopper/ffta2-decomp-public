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

extern const u16 gMslCharacterClasses[];

#define ISDIGIT(c) (((c) < 0 || (c) >= 128) ? 0 : (gMslCharacterClasses[c] & 8))

char *MslPrintf_ParseFormat(char *fmt, char **arg, Fmt *out)
{
    Fmt f;
    char *s = fmt;
    s32 c;
    s32 found;

    f.just = 1;
    f.sign = 0;
    f.hasprec = 0;
    f.alt = 0;
    f.len = 0;
    f.width = 0;
    f.prec = 0;

    if ((c = *++s) == '%') {
        f.conv = c;
        *out = f;
        return ++s;
    }

    for (;;) {
        found = 1;
        switch (c) {
        case '-':
            f.just = 0;
            break;
        case '+':
            f.sign = 1;
            break;
        case ' ':
            if (f.sign != 1) f.sign = 2;
            break;
        case '#':
            f.alt = 1;
            break;
        case '0':
            if (f.just != 0) f.just = 2;
            break;
        default:
            found = 0;
            break;
        }
        if (found) c = *++s; else break;
    }

    if (c == '*') {
        f.width = *(s32 *)((*arg += 4) - 4);
        if (f.width < 0) {
            f.just = 0;
            f.width = -f.width;
        }
        c = *++s;
    } else {
        while (ISDIGIT(c)) {
            f.width = f.width * 10 + (c - '0');
            c = *++s;
        }
    }

    if (f.width > 509) {
        f.conv = 0xff;
        *out = f;
        return ++s;
    }

    if (c == '.') {
        f.hasprec = 1;
        if ((c = *++s) == '*') {
            f.prec = *(s32 *)((*arg += 4) - 4);
            if (f.prec < 0) f.hasprec = 0;
            c = *++s;
        } else {
            while (ISDIGIT(c)) {
                f.prec = f.prec * 10 + (c - '0');
                c = *++s;
            }
        }
    }

    found = 1;
    switch (c) {
    case 'h':
        f.len = 2;
        if (s[1] == 'h') {
            f.len = 1;
            c = *++s;
        }
        break;
    case 'l':
        f.len = 3;
        if (s[1] == 'l') {
            f.len = 4;
            c = *++s;
        }
        break;
    case 'L':
        f.len = 9;
        break;
    case 'j':
        f.len = 6;
        break;
    case 't':
        f.len = 8;
        break;
    case 'z':
        f.len = 7;
        break;
    default:
        found = 0;
        break;
    }
    if (found) c = *++s;

    f.conv = c;
    switch (c) {
    case 'd':
    case 'i':
    case 'u':
    case 'o':
    case 'x':
    case 'X':
        if (f.len == 9) {
            f.conv = 0xff;
        } else if (!f.hasprec) {
            f.prec = 1;
        } else if (f.just == 2) {
            f.just = 1;
        }
        break;
    case 'f':
    case 'F':
        if (f.len == 2 || f.len == 6 || f.len == 7 || f.len == 8 || f.len == 4) {
            f.conv = 0xff;
        } else if (!f.hasprec) {
            f.prec = 6;
        }
        break;
    case 'a':
    case 'A':
        if (!f.hasprec) f.prec = 0xd;
        if (f.len == 2 || f.len == 6 || f.len == 7 || f.len == 8 || f.len == 4 || f.len == 1) {
            f.conv = 0xff;
        }
        break;
    case 'g':
    case 'G':
        if (f.prec == 0) f.prec = 1;
    case 'e':
    case 'E':
        if (f.len == 2 || f.len == 6 || f.len == 7 || f.len == 8 || f.len == 4 || f.len == 1) {
            f.conv = 0xff;
        } else if (!f.hasprec) {
            f.prec = 6;
        }
        break;
    case 'p':
        f.conv = 'x';
        f.alt = 1;
        f.len = 3;
        f.prec = 8;
        break;
    case 'c':
        if (f.len == 3) {
            f.len = 5;
        } else if (f.hasprec || f.len != 0) {
            f.conv = 0xff;
        }
        break;
    case 's':
        if (f.len == 3) {
            f.len = 5;
        } else if (f.len != 0) {
            f.conv = 0xff;
        }
        break;
    case 'n':
        if (f.len == 9) f.conv = 0xff;
        break;
    default:
        f.conv = 0xff;
        break;
    }
    *out = f;
    return ++s;
}
