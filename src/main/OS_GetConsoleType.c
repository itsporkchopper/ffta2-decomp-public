#include "types.h"

extern u32 gOsConsoleTypeCache;

u32 OS_GetConsoleType(void)
{
    return gOsConsoleTypeCache = 0x82000001;
}
