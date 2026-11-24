#include "types.h"

extern void func_02028278(void *o);
extern void Task_Create(u32 a, void *f, u32 c, u32 d);

void func_0202833c(void)
{
    Task_Create(3, func_02028278, 0x400, 0xad);
}
