#include "types.h"

char *func_02013fd8(char *dst, const char *src)
{
    char *d = dst;
    u32 a = (u32)src & 3;
    u32 b = (u32)dst & 3;
    u32 w;
    u32 c;
    u32 t;
    u32 t2;
    if (b == a) {
        if (a != 0) {
            c = *(u8 *)src;
            *(u8 *)d = c;
            if (c == 0) {
                return dst;
            }
            a = 3 - a;
            while (a != 0) {
                c = *(u8 *)++src;
                *(u8 *)++d = c;
                if (c == 0) {
                    return dst;
                }
                a--;
            }
            d++;
            src++;
        }
        w = *(u32 *)src;
        if ((((w + 0xfefefeff) & ~w) & 0x80808080) == 0) {
            d -= 4;
            do {
 *(u32 *)(d += 4) = w;
 w = *(u32 *)(src += 4);
 t = w + 0xfefefeff;
 t2 = ~w;
 t = t & t2;
 } while ((t & 0x80808080) == 0);
            d += 4;
        }
    }
    c = *(u8 *)src;
    *(u8 *)d = c;
    if (c == 0) {
        return dst;
    }
    do {
        c = *(u8 *)++src;
        *(u8 *)++d = c;
    } while (c != 0);
    return dst;
}
