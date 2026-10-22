#include "types.h"

extern int func_02006c28(char *buf, u32 size, const char *fmt, char *va);

int func_02006c10(char *buf, const char *fmt, char *va)
{
    return func_02006c28(buf, 0x7fffffff, fmt, va);
}
