#include "types.h"

s32 func_02014120(const char *a, const char *b)
{
    u32 x;
    u32 y;
    u32 n;
    u32 t;
    u32 t2;
    s32 d;
    x = *(u8 *)a;
    d = x - *(u8 *)b;
    if (d != 0) {
        return d;
    }
    n = (u32)a & 3;
    if (((u32)b & 3) == n) {
        if (n != 0) {
            if (x == 0) {
                return 0;
            }
            n = 3 - n;
            if (n != 0) {
                do {
                    x = *(u8 *)++a;
                    d = x - *(u8 *)++b;
                    if (d != 0) {
                        return d;
                    }
                    if (x == 0) {
                        return 0;
                    }
                    n--;
                } while (n != 0);
            }
            a++;
            b++;
        }
        x = *(u32 *)a;
        t = x + 0xfefefeff;
        t2 = ~x;
        t = t & t2;
        y = *(u32 *)b;
        if ((t & 0x80808080) == 0) {
            if (x == y) {
                do {
                    x = *(u32 *)(a += 4);
                    y = *(u32 *)(b += 4);
                    if (((x + 0xfefefeff) & 0x80808080) != 0) {
                        goto bytes;
                    }
                } while (x == y);
            }
            a--;
            b--;
            goto tail;
        }
    bytes:
        x = *(u8 *)a;
        d = x - *(u8 *)b;
        if (d != 0) {
            return d;
        }
    }
tail:
    if (x == 0) {
        return 0;
    }
    do {
        x = *(u8 *)++a;
        d = x - *(u8 *)++b;
        if (d != 0) {
            return d;
        }
    } while (x != 0);
    return 0;
}
