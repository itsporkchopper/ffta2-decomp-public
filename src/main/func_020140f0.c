#include "types.h"

char *func_020140f0(char *dst, const char *src)
{
    char *p;
    char *d = dst;
    while (*d++ != 0) {
    }
    d--;
    do {
        char c = *src++;
        p = d;
        *d++ = c;
    } while (*p != 0);
    return dst;
}
