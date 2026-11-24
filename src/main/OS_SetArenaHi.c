#include "types.h"

void OS_SetArenaHi(u32 n, u32 v)
{
    ((u32 *)0x027ffdc4)[n] = v;
}
