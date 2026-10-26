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

extern char *func_02014234(const char *s, int c);
extern u32 func_02013fbc(const char *s);
extern char *func_02011e50(char *fmt, char **arg, Fmt *out);
extern char *func_0201262c(s64 num, char *buff, Fmt f);
extern char *func_020123e0(s32 num, char *buff, Fmt f);
extern char *func_02012f28(long double num, char *buff, Fmt f);
extern char *func_02012928(long double num, char *buff, Fmt f);
extern s32 func_02011d8c(char *dst, const void *src, u32 n);
extern void *func_02011e24(const void *s, int c, u32 n);
extern const char data_0211bd24[];
extern const char data_0211bd28[];

#define VA32(ap) (*(s32 *)((ap += 4) - 4))

s32 func_0201368c(WriteProc cb, void *ctx, const char *format_ptr, char *arg)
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
        curr_format = func_02014234(format_ptr, '%');
        if (curr_format == 0) {
            num_chars = func_02013fbc(format_ptr);
            chars_written = (s32)((u32)chars_written + (u32)num_chars);
            if (num_chars != 0 && !cb(ctx, format_ptr, num_chars)) {
                return -1;
            }
            break;
        }
        num_chars = curr_format - format_ptr;
        chars_written = (s32)((u32)chars_written + (u32)num_chars);
        if (num_chars != 0 && !cb(ctx, format_ptr, num_chars)) {
            return -1;
        }
        format_ptr = func_02011e50(curr_format, &arg, &format);

        if ((s32)format.conv > 'a') goto above_a;
        if ((s32)format.conv >= 'a') goto c_97;
        if ((s32)format.conv > 'G') goto above_G;
        switch ((s32)format.conv) {
        case 'A': goto c_65;
        case 'B': case 'C': case 'D': goto conversion_error;
        case 'E': case 'F': case 'G': goto c_101;
        default: goto below_A;
        }
    below_A:
        switch ((s32)format.conv) { case '%': goto c_37; default: goto conversion_error; }
    above_G:
        switch ((s32)format.conv) { case 'X': goto c_111; default: goto conversion_error; }
    above_a:
        if ((s32)format.conv > 'u') goto above_u;
        switch ((s32)format.conv) {
        case 'd': goto c_100;
        case 'e': case 'f': case 'g': goto c_101;
        case 'h': case 'j': case 'k': case 'l': case 'm': case 'p': case 'q': case 'r': case 't': goto conversion_error;
        case 'i': goto c_100;
        case 'n': goto c_110;
        case 'o': goto c_111;
        case 's': goto c_115;
        case 'u': goto c_111;
        default: goto below_d;
        }
    below_d:
        switch ((s32)format.conv) { case 'c': goto c_99; default: goto conversion_error; }
    above_u:
        if ((s32)format.conv > 'x') goto above_x;
        switch ((s32)format.conv) { case 'x': goto c_111; default: goto conversion_error; }
    above_x:
        switch ((s32)format.conv) { case 0xff: goto conversion_error; default: goto conversion_error; }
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
                buff_ptr = func_0201262c(ll, buff + 512, format);
                if (buff_ptr != 0) {
                    goto ok_0;
                }
                goto conversion_error;
            } else {
                buff_ptr = func_020123e0(long_num, buff + 512, format);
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
                buff_ptr = func_0201262c(ll, buff + 512, format);
                if (buff_ptr != 0) {
                    goto ok_1;
                }
                goto conversion_error;
            } else {
                buff_ptr = func_020123e0(long_num, buff + 512, format);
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
            buff_ptr = func_02012f28(ldn, buff + 512, format);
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
            buff_ptr = func_02012928(ldn, buff + 512, format);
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
                    ws = data_0211bd24;
                }
                if (func_02011d8c(buff, ws, 512) < 0) {
                    goto conversion_error;
                }
                buff_ptr = buff;
            } else {
                buff_ptr = (char *)VA32(arg);
            }
            if (buff_ptr == 0) {
                buff_ptr = (char *)data_0211bd28;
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
                e = func_02011e24(buff_ptr, 0, num_chars);
                if (e != 0) {
                    num_chars = e - buff_ptr;
                }
            } else {
                num_chars = func_02013fbc(buff_ptr);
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
            n = func_02013fbc(curr_format);
            if (n != 0) {
                if (!cb(ctx, curr_format, n)) {
                    return -1;
                }
            }
            return (s32)((u32)chars_written + (u32)n);
    conversion_done:

        n = num_chars;
        if (format.just != 0) {
            fill_char = (format.just == 2) ? '0' : ' ';
            if ((*buff_ptr == '+' || *buff_ptr == '-' || *buff_ptr == ' ') && fill_char == '0') {
                if (!cb(ctx, buff_ptr, 1)) {
                    return -1;
                }
                buff_ptr++;
                num_chars = (s32)((u32)num_chars - 1u);
            }
            if (n < format.width) {
                do {
                    if (!cb(ctx, &fill_char, 1)) {
                        return -1;
                    }
                    n++;
                } while (n < format.width);
            }
        }
        if (num_chars != 0) {
            if (!cb(ctx, buff_ptr, num_chars)) {
                return -1;
            }
        }
        if (format.just == 0 && n < format.width) {
            do {
                pad = ' ';
                if (!cb(ctx, &pad, 1)) {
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
