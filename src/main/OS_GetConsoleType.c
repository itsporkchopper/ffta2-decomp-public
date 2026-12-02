#include "types.h"

u32 gOsConsoleTypeCache = 0xffffffff;

u32 OS_GetConsoleType(void)
{
    return gOsConsoleTypeCache = 0x82000001;
}
