#include "types.h"

void OS_SetArenaLo(u32 n, u32 v)
{
    ((u32 *)0x027ffda0)[n] = v;
}
