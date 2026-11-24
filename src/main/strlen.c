#include "types.h"

u32 strlen(const char *s)
{
    u32 n = -1;
    do {
        n++;
    } while (*s++ != 0);
    return n;
}
