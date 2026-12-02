#include "types.h"
extern void Mem_AllocHeap5(void);
extern void Mem_AllocHeap6OrHeap5Tail(void);
extern u32 File_ReadWithAllocator(u32 path, u32 sizeOut, u32 task, void (*allocBuffer)(void));
u32 File_ReadAllocated(u32 path, u32 byteCountOut, u32 task, u32 allocateFromHeap5)
{
    return File_ReadWithAllocator(path, byteCountOut, task, allocateFromHeap5 ? Mem_AllocHeap5 : Mem_AllocHeap6OrHeap5Tail);
}
