#include "types.h"

extern int OS_VSNPrintf(char *buf, u32 size, const char *fmt, char *va);

int OS_VSPrintf(char *buf, const char *fmt, char *va)
{
    return OS_VSNPrintf(buf, 0x7fffffff, fmt, va);
}
