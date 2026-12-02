#include "types.h"

u32 strlen(const char *buf)
{
    u32 n = -1;
    do {
        n++;
    } while (*buf++ != 0);
    return n;
}
