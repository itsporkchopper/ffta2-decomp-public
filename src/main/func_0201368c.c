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
    s32 num_chars;
    s32 n;
    char *buff_ptr;
    s32 long_num;
    long double ldn;
    char buff[512];
    Fmt format;
    char fill_char = ' ';
    char pad;
    s64 ll;
    char *curr_format;
    u8 cc;

    if (*format_ptr == 0) {
        return chars_written;
    }
    do {
        curr_format = func_02014234(format_ptr, '%');
        if (curr_format == 0) {
            num_chars = func_02013fbc(format_ptr);
            chars_written += num_chars;
            if (num_chars != 0 && !cb(ctx, format_ptr, num_chars)) {
                return -1;
            }
            break;
        }
        num_chars = curr_format - format_ptr;
        chars_written += num_chars;
        if (num_chars != 0 && !cb(ctx, format_ptr, num_chars)) {
            return -1;
        }
        format_ptr = func_02011e50(curr_format, &arg, &format);

        cc = format.conv;
        if (cc > 'a') {
            if (cc > 'u') {
                if (cc > 'x') {
                    if (cc == 0xff) {
                    }
                    goto L_err;
                } else if (cc == 'x') {
                    goto L_u;
                }
                goto L_err;
            }
            switch (cc) {
            case 'd':
            case 'i':
                goto L_d;
            case 'e':
            case 'f':
            case 'g':
                goto L_f;
            case 'n':
                goto L_n;
            case 'o':
            case 'u':
                goto L_u;
            case 's':
                goto L_s;
            default:
                if (cc == 'c') {
                    goto L_c;
                }
                goto L_err;
            }
        } else if (cc == 'a') {
            goto L_a;
        } else {
            if (cc > 'G') {
                if (cc == 'X') {
                    goto L_u;
                }
                goto L_err;
            }
            switch (cc) {
            case 'A':
                goto L_a;
            case 'E':
            case 'F':
            case 'G':
                goto L_f;
            default:
                if (cc == '%') {
                    goto L_pct;
                }
                goto L_err;
            }
        }
    L_d:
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
                if ((buff_ptr = func_0201262c(ll, buff + 512, format)) == 0) {
                    goto L_err;
                }
            } else {
                if ((buff_ptr = func_020123e0(long_num, buff + 512, format)) == 0) {
                    goto L_err;
                }
            }
            num_chars = buff + 511 - buff_ptr;
            goto join;
    L_u:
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
                if ((buff_ptr = func_0201262c(ll, buff + 512, format)) == 0) {
                    goto L_err;
                }
            } else {
                if ((buff_ptr = func_020123e0(long_num, buff + 512, format)) == 0) {
                    goto L_err;
                }
            }
            num_chars = buff + 511 - buff_ptr;
            goto join;
    L_f: {
            if (format.len == 9) {
                ldn = *(long double *)((arg += 8) - 8);
            } else {
                ldn = *(double *)((arg += 8) - 8);
            }
            buff_ptr = func_02012f28(ldn, buff + 512, format);
            if (buff_ptr == 0) {
                goto L_err;
            }
            num_chars = buff + 511 - buff_ptr;
            goto join;
        }
    L_a: {
            if (format.len == 9) {
                ldn = *(long double *)((arg += 8) - 8);
            } else {
                ldn = *(double *)((arg += 8) - 8);
            }
            buff_ptr = func_02012928(ldn, buff + 512, format);
            if (buff_ptr == 0) {
                goto L_err;
            }
            num_chars = buff + 511 - buff_ptr;
            goto join;
        }
    L_s:
            if (format.len == 5) {
                const void *ws = (const void *)VA32(arg);
                if (ws == 0) {
                    ws = data_0211bd24;
                }
                if (func_02011d8c(buff, ws, 512) < 0) {
                    goto L_err;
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
            goto join;
    L_n: {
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
    L_c:
            buff_ptr = buff;
            buff[0] = VA32(arg);
            num_chars = 1;
            goto join;
    L_pct:
            buff[0] = '%';
            buff_ptr = buff;
            num_chars = 1;
            goto join;
    L_err:
            num_chars = func_02013fbc(curr_format);
            if (num_chars != 0) {
                if (!cb(ctx, curr_format, num_chars)) {
                    return -1;
                }
            }
            return chars_written + num_chars;

    join:
        n = num_chars;
        if (format.just != 0) {
            fill_char = (format.just == 2) ? '0' : ' ';
            if ((*buff_ptr == '+' || *buff_ptr == '-' || *buff_ptr == ' ') && fill_char == '0') {
                if (!cb(ctx, buff_ptr, 1)) {
                    return -1;
                }
                buff_ptr++;
                num_chars--;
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
        chars_written += n;
    } while (*format_ptr != 0);
    return chars_written;
}
