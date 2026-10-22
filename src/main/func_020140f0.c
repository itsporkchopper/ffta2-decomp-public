#include "types.h"

char *func_020140f0(char *dst, const char *src)
{
    char *d = dst;
    while (*d++ != 0) {
    }
    d--;
    while ((*d++ = *src++) != 0) {
    }
    return dst;
}
