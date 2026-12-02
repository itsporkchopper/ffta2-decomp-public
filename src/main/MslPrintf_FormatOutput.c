#pragma opt_lifetimes off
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

typedef BOOL (*WriteProc)(void *, const char *, u32);

extern char *strchr(const char *s, int c);
extern u32 strlen(const char *buf);
extern char *MslPrintf_ParseFormat(char *fmt, char **arg, Fmt *out);
extern char *MslPrintf_FormatLongLong(s64 num, char *buff, Fmt f);
extern char *MslPrintf_FormatLong(s32 num, char *buff, Fmt f);
extern char *MslPrintf_FormatDecimalFloat(long double num, char *buff, Fmt f);
extern char *MslPrintf_FormatHexFloat(long double num, char *buff, Fmt f);
extern s32 wcstombs(char *dst, const void *src, u32 n);
extern void *memchr(const void *s, int c, u32 n);
extern const char gMslPrintfWideEmptyStorage[];
extern const char gMslPrintfNarrowEmptyStorage[];

#define VA32(ap) (*(s32 *)((ap += 4) - 4))

s32 MslPrintf_FormatOutput(WriteProc writeProc, void *ctx, const char *format_ptr, char *arg)
{
    s32 chars_written = 0;
    s32 n;
    char *buff_ptr;
    s32 long_num;
    s32 num_chars;
    char buff[512];
    Fmt format;
    char fill_char = ' ';
    char pad;
    s64 ll;
    char *curr_format;

    if (*format_ptr == 0) {
        goto done;
    }
    do {
        curr_format = strchr(format_ptr, '%');
        if (curr_format == 0) {
            num_chars = strlen(format_ptr);
            chars_written = (s32)((u32)chars_written + (u32)num_chars);
            if (num_chars != 0 && !writeProc(ctx, format_ptr, num_chars)) {
                return -1;
            }
            break;
        }
        num_chars = curr_format - format_ptr;
        chars_written = (s32)((u32)chars_written + (u32)num_chars);
        if (num_chars != 0 && !writeProc(ctx, format_ptr, num_chars)) {
            return -1;
        }
        format_ptr = MslPrintf_ParseFormat(curr_format, &arg, &format);

        switch ((s32)format.conv) {
        case 37: goto c_37;
        case 65: goto c_65;
        case 69: goto c_101;
        case 70: goto c_101;
        case 71: goto c_101;
        case 88: goto c_111;
        case 97: goto c_97;
        case 99: goto c_99;
        case 100: goto c_100;
        case 101: goto c_101;
        case 102: goto c_101;
        case 103: goto c_101;
        case 105: goto c_100;
        case 110: goto c_110;
        case 111: goto c_111;
        case 115: goto c_115;
        case 117: goto c_111;
        case 120: goto c_111;
        case 255: goto conversion_error;
        default: goto conversion_error;
        }
        c_100:
        c_105:
            if (format.len == 3) {
                long_num = *(long *)((arg += 4) - 4);
            } else if (format.len == 4) {
                ll = *(s64 *)((arg += 8) - 8);
            } else if (format.len == 6) {
                ll = *(s64 *)((arg += 8) - 8);
            } else if (format.len == 7) {
                long_num = *(long *)((arg += 4) - 4);
            } else if (format.len == 8) {
                long_num = *(long *)((arg += 4) - 4);
            } else {
                long_num = *(int *)((arg += 4) - 4);
            }
            if (format.len == 2) {
                long_num = (s16)long_num;
            }
            if (format.len == 1) {
                long_num = (s8)long_num;
            }
            if (format.len == 4 || format.len == 6) {
                buff_ptr = MslPrintf_FormatLongLong(ll, buff + 512, format);
                if (buff_ptr != 0) {
                    goto ok_0;
                }
                goto conversion_error;
            } else {
                buff_ptr = MslPrintf_FormatLong(long_num, buff + 512, format);
                if (buff_ptr != 0) {
                    goto ok_0;
                }
                goto conversion_error;
            }
        ok_0:
            num_chars = buff + 511 - buff_ptr;
            goto conversion_done;
        c_111:
        c_117:
        c_120:
        c_88:
            if (format.len == 3) {
                long_num = *(long *)((arg += 4) - 4);
            } else if (format.len == 4) {
                ll = *(s64 *)((arg += 8) - 8);
            } else if (format.len == 6) {
                ll = *(s64 *)((arg += 8) - 8);
            } else if (format.len == 7) {
                long_num = *(long *)((arg += 4) - 4);
            } else if (format.len == 8) {
                long_num = *(long *)((arg += 4) - 4);
            } else {
                long_num = *(int *)((arg += 4) - 4);
            }
            if (format.len == 2) {
                long_num = (u16)long_num;
            }
            if (format.len == 1) {
                long_num = (u8)long_num;
            }
            if (format.len == 4 || format.len == 6) {
                buff_ptr = MslPrintf_FormatLongLong(ll, buff + 512, format);
                if (buff_ptr != 0) {
                    goto ok_1;
                }
                goto conversion_error;
            } else {
                buff_ptr = MslPrintf_FormatLong(long_num, buff + 512, format);
                if (buff_ptr != 0) {
                    goto ok_1;
                }
                goto conversion_error;
            }
        ok_1:
            num_chars = buff + 511 - buff_ptr;
            goto conversion_done;
        c_101:
        c_69:
        c_102:
        c_70:
        c_103:
        c_71: {
            long double ldn;
            if (format.len == 9) {
                ldn = *(long double *)((arg += 8) - 8);
            } else {
                ldn = *(double *)((arg += 8) - 8);
            }
            buff_ptr = MslPrintf_FormatDecimalFloat(ldn, buff + 512, format);
            if (buff_ptr == 0) {
                goto conversion_error;
            }
            num_chars = buff + 511 - buff_ptr;
            goto conversion_done;
        }
        c_97:
        c_65: {
            long double ldn;
            if (format.len == 9) {
                ldn = *(long double *)((arg += 8) - 8);
            } else {
                ldn = *(double *)((arg += 8) - 8);
            }
            buff_ptr = MslPrintf_FormatHexFloat(ldn, buff + 512, format);
            if (buff_ptr == 0) {
                goto conversion_error;
            }
            num_chars = buff + 511 - buff_ptr;
            goto conversion_done;
        }
        c_115:
            if (format.len == 5) {
                const void *ws = (const void *)VA32(arg);
                if (ws == 0) {
                    ws = gMslPrintfWideEmptyStorage;
                }
                if (wcstombs(buff, ws, 512) < 0) {
                    goto conversion_error;
                }
                buff_ptr = buff;
            } else {
                buff_ptr = (char *)VA32(arg);
            }
            if (buff_ptr == 0) {
                buff_ptr = (char *)gMslPrintfNarrowEmptyStorage;
            }
            if (format.alt) {
                num_chars = *(u8 *)buff_ptr++;
                if (format.hasprec) {
                    if (num_chars > format.prec) {
                        num_chars = format.prec;
                    }
                }
            } else if (format.hasprec) {
                char *e;
                num_chars = format.prec;
                e = memchr(buff_ptr, 0, num_chars);
                if (e != 0) {
                    num_chars = e - buff_ptr;
                }
            } else {
                num_chars = strlen(buff_ptr);
            }
            goto conversion_done;
        c_110: {
            void *np = (void *)VA32(arg);
            switch (format.len) {
            case 0:
                *(s32 *)np = chars_written;
                break;
            case 2:
                *(s16 *)np = chars_written;
                break;
            case 3:
                *(s32 *)np = chars_written;
                break;
            case 6:
                *(s64 *)np = chars_written;
                break;
            case 7:
                *(s32 *)np = chars_written;
                break;
            case 8:
                *(s32 *)np = chars_written;
                break;
            case 4:
                *(s64 *)np = chars_written;
                break;
            }
            continue;
        }
        c_99:
            buff_ptr = buff;
            buff[0] = VA32(arg);
            num_chars = 1;
            goto conversion_done;
        c_37:
            buff[0] = '%';
            buff_ptr = buff;
            num_chars = 1;
            goto conversion_done;
        c_104:
        conversion_error:
            n = strlen(curr_format);
            if (n != 0) {
                if (!writeProc(ctx, curr_format, n)) {
                    return -1;
                }
            }
            return (s32)((u32)chars_written + (u32)n);
    conversion_done:

        n = num_chars;
        if (format.just != 0) {
            fill_char = (format.just == 2) ? '0' : ' ';
            if ((*buff_ptr == '+' || *buff_ptr == '-' || *buff_ptr == ' ') && fill_char == '0') {
                if (!writeProc(ctx, buff_ptr, 1)) {
                    return -1;
                }
                buff_ptr++;
                num_chars = (s32)((u32)num_chars - 1u);
            }
            if (n < format.width) {
                do {
                    if (!writeProc(ctx, &fill_char, 1)) {
                        return -1;
                    }
                    n++;
                } while (n < format.width);
            }
        }
        if (num_chars != 0) {
            if (!writeProc(ctx, buff_ptr, num_chars)) {
                return -1;
            }
        }
        if (format.just == 0 && n < format.width) {
            do {
                pad = ' ';
                if (!writeProc(ctx, &pad, 1)) {
                    return -1;
                }
                n++;
            } while (n < format.width);
        }
        chars_written = (s32)((u32)chars_written + (u32)n);
    } while (*format_ptr != 0);
done:
    return chars_written;
}
