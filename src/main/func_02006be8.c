#include "types.h"

extern int func_02006c10(char *buf, const char *fmt, char *va);

int func_02006be8(char *buf, const char *fmt, ...)
{
    char *va = (char *)(((u32)&fmt & ~3) + 4);

    return func_02006c10(buf, fmt, va);
}
