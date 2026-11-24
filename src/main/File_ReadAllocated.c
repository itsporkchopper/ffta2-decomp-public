#include "types.h"
extern void Mem_AllocHeap5(void);
extern void Mem_AllocHeap6OrHeap5Tail(void);
extern u32 File_ReadWithAllocator(u32 a, u32 b, u32 c, void (*d)(void));
u32 File_ReadAllocated(u32 a, u32 b, u32 c, u32 d)
{
    return File_ReadWithAllocator(a, b, c, d ? Mem_AllocHeap5 : Mem_AllocHeap6OrHeap5Tail);
}
