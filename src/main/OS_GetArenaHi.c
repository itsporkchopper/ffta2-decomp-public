#include "types.h"

u32 OS_GetArenaHi(u32 n)
{
    return ((u32 *)0x027ffdc4)[n];
}
