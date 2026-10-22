#include "types.h"

void func_020035ec(u32 a)
{
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~7) | a;
}
