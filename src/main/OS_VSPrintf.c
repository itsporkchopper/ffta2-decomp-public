#include "types.h"

extern s32 OS_VSNPrintf(s8 *dst, u32 len, const s8 *fmt, s8 *ap);

int OS_VSPrintf(char *buf, const char *fmt, char *va)
{
    return OS_VSNPrintf((s8 *)buf, 0x7fffffff, (const s8 *)fmt, (s8 *)va);
}
