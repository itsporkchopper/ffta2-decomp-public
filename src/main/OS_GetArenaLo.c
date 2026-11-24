#include "types.h"

u32 OS_GetArenaLo(u32 n)
{
    return ((u32 *)0x027ffda0)[n];
}
