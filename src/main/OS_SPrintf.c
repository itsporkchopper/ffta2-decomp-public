#include "types.h"
#include "os_printf.h"

extern int OS_VSPrintf(char *buf, const char *fmt, char *va);

int OS_SPrintf(char *buf, const char *fmt, ...)
{
    char *va = (char *)(((u32)&fmt & ~3) + 4);

    return OS_VSPrintf(buf, fmt, va);
}
