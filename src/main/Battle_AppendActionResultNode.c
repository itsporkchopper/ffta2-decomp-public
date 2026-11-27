#include "types.h"

extern void *Mem_AllocHeap5Tail(u32);
extern void MI_CpuFill8(void *, u32, u32);
extern u32 List_Count(u32);
extern u32 List_Append(u32, void *);

void *Battle_AppendActionResultNode(u8 *a)
{
    u32 *p = Mem_AllocHeap5Tail(0x48);
    MI_CpuFill8(p, 0, 0x48);
    p[3] = List_Count(*(u32 *)(a + 0x14));
    *(u32 *)(a + 0x14) = List_Append(*(u32 *)(a + 0x14), p);
    return p;
}
