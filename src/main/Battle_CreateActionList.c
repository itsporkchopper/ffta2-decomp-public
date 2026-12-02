#include "types.h"

extern void *Mem_AllocHeap5Tail(u32);
extern void MI_CpuFill8(void *, u32, u32);

void *Battle_CreateActionList(void)
{
    void *resultListOwner = Mem_AllocHeap5Tail(0x20);
    MI_CpuFill8(resultListOwner, 0, 0x20);
    return resultListOwner;
}
