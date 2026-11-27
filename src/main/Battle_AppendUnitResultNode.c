#include "types.h"

extern void *Mem_AllocHeap5Tail(u32);
extern void MI_CpuFill8(void *, u32, u32);
extern u32 List_Count(u32);
extern u32 List_Append(u32, void *);

void *Battle_AppendUnitResultNode(u8 *a, s32 b, s32 c)
{
    u32 *p = Mem_AllocHeap5Tail(0x17c);
    MI_CpuFill8(p, 0, 0x17c);
    if (b != 0) {
        p[3] = List_Count(*(u32 *)(a + 0x40));
        *(u32 *)(a + 0x40) = List_Append(*(u32 *)(a + 0x40), p);
    } else if (c != 0) {
        p[3] = List_Count(*(u32 *)(a + 0x44));
        *(u32 *)(a + 0x44) = List_Append(*(u32 *)(a + 0x44), p);
    } else {
        p[3] = List_Count(*(u32 *)(a + 0x3c));
        *(u32 *)(a + 0x3c) = List_Append(*(u32 *)(a + 0x3c), p);
    }
    return p;
}
