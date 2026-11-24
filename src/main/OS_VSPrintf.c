#include "types.h"

extern int func_02006c28(char *buf, u32 size, const char *fmt, char *va);

int OS_VSPrintf(char *buf, const char *fmt, char *va)
{
    return func_02006c28(buf, 0x7fffffff, fmt, va);
}
