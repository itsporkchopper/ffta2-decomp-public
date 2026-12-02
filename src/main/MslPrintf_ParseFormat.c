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
    Fmt parsedFormat;
    char *cursor = fmt;
    s32 currentChar;
    s32 found;

    parsedFormat.just = 1;
    parsedFormat.sign = 0;
    parsedFormat.hasprec = 0;
    parsedFormat.alt = 0;
    parsedFormat.len = 0;
    parsedFormat.width = 0;
    parsedFormat.prec = 0;

    if ((currentChar = *++cursor) == '%') {
        parsedFormat.conv = currentChar;
        *out = parsedFormat;
        return ++cursor;
    }

    for (;;) {
        found = 1;
        switch (currentChar) {
        case '-':
            parsedFormat.just = 0;
            break;
        case '+':
            parsedFormat.sign = 1;
            break;
        case ' ':
            if (parsedFormat.sign != 1) parsedFormat.sign = 2;
            break;
        case '#':
            parsedFormat.alt = 1;
            break;
        case '0':
            if (parsedFormat.just != 0) parsedFormat.just = 2;
            break;
        default:
            found = 0;
            break;
        }
        if (found) currentChar = *++cursor; else break;
    }

    if (currentChar == '*') {
        parsedFormat.width = *(s32 *)((*arg += 4) - 4);
        if (parsedFormat.width < 0) {
            parsedFormat.just = 0;
            parsedFormat.width = -parsedFormat.width;
        }
        currentChar = *++cursor;
    } else {
        while (ISDIGIT(currentChar)) {
            parsedFormat.width = parsedFormat.width * 10 + (currentChar - '0');
            currentChar = *++cursor;
        }
    }

    if (parsedFormat.width > 509) {
        parsedFormat.conv = 0xff;
        *out = parsedFormat;
        return ++cursor;
    }

    if (currentChar == '.') {
        parsedFormat.hasprec = 1;
        if ((currentChar = *++cursor) == '*') {
            parsedFormat.prec = *(s32 *)((*arg += 4) - 4);
            if (parsedFormat.prec < 0) parsedFormat.hasprec = 0;
            currentChar = *++cursor;
        } else {
            while (ISDIGIT(currentChar)) {
                parsedFormat.prec = parsedFormat.prec * 10 + (currentChar - '0');
                currentChar = *++cursor;
            }
        }
    }

    found = 1;
    switch (currentChar) {
    case 'h':
        parsedFormat.len = 2;
        if (cursor[1] == 'h') {
            parsedFormat.len = 1;
            currentChar = *++cursor;
        }
        break;
    case 'l':
        parsedFormat.len = 3;
        if (cursor[1] == 'l') {
            parsedFormat.len = 4;
            currentChar = *++cursor;
        }
        break;
    case 'L':
        parsedFormat.len = 9;
        break;
    case 'j':
        parsedFormat.len = 6;
        break;
    case 't':
        parsedFormat.len = 8;
        break;
    case 'z':
        parsedFormat.len = 7;
        break;
    default:
        found = 0;
        break;
    }
    if (found) currentChar = *++cursor;

    parsedFormat.conv = currentChar;
    switch (currentChar) {
    case 'd':
    case 'i':
    case 'u':
    case 'o':
    case 'x':
    case 'X':
        if (parsedFormat.len == 9) {
            parsedFormat.conv = 0xff;
        } else if (!parsedFormat.hasprec) {
            parsedFormat.prec = 1;
        } else if (parsedFormat.just == 2) {
            parsedFormat.just = 1;
        }
        break;
    case 'f':
    case 'F':
        if (parsedFormat.len == 2 || parsedFormat.len == 6 || parsedFormat.len == 7 || parsedFormat.len == 8 || parsedFormat.len == 4) {
            parsedFormat.conv = 0xff;
        } else if (!parsedFormat.hasprec) {
            parsedFormat.prec = 6;
        }
        break;
    case 'a':
    case 'A':
        if (!parsedFormat.hasprec) parsedFormat.prec = 0xd;
        if (parsedFormat.len == 2 || parsedFormat.len == 6 || parsedFormat.len == 7 || parsedFormat.len == 8 || parsedFormat.len == 4 || parsedFormat.len == 1) {
            parsedFormat.conv = 0xff;
        }
        break;
    case 'g':
    case 'G':
        if (parsedFormat.prec == 0) parsedFormat.prec = 1;
    case 'e':
    case 'E':
        if (parsedFormat.len == 2 || parsedFormat.len == 6 || parsedFormat.len == 7 || parsedFormat.len == 8 || parsedFormat.len == 4 || parsedFormat.len == 1) {
            parsedFormat.conv = 0xff;
        } else if (!parsedFormat.hasprec) {
            parsedFormat.prec = 6;
        }
        break;
    case 'p':
        parsedFormat.conv = 'x';
        parsedFormat.alt = 1;
        parsedFormat.len = 3;
        parsedFormat.prec = 8;
        break;
    case 'c':
        if (parsedFormat.len == 3) {
            parsedFormat.len = 5;
        } else if (parsedFormat.hasprec || parsedFormat.len != 0) {
            parsedFormat.conv = 0xff;
        }
        break;
    case 's':
        if (parsedFormat.len == 3) {
            parsedFormat.len = 5;
        } else if (parsedFormat.len != 0) {
            parsedFormat.conv = 0xff;
        }
        break;
    case 'n':
        if (parsedFormat.len == 9) parsedFormat.conv = 0xff;
        break;
    default:
        parsedFormat.conv = 0xff;
        break;
    }
    *out = parsedFormat;
    return ++cursor;
}
