#include "types.h"

char *func_020140a0(char *dst, const char *src, u32 n)
{
    char *d = dst;
    if (n == 0) {
        return dst;
    }
    do {
        char c = *src++;
        char *p = d;
        *d++ = c;
        if (*p == 0) {
            n--;
            if (n == 0) {
                return dst;
            }
            do {
                *d++ = 0;
            } while (--n != 0);
            return dst;
        }
    } while (--n != 0);
    return dst;
}
