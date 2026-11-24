#include "types.h"

extern void MI_Copy32B(u32, u32);

void func_02004fa8(u32 p)
{
    MI_Copy32B(p, 0x4000360);
}
