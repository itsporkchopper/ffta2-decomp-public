#include "types.h"
extern s32 ResourceHeap_Free(s32 a, s32 b);
extern s32 Mem_Free(s32 a);
s32 Mem_FreeAny(s32 ptr)
{
    s32 freed;
    freed = ResourceHeap_Free(0, ptr);
    if (freed != 0) return freed;
    freed = ResourceHeap_Free(3, ptr);
    if (freed != 0) return freed;
    freed = ResourceHeap_Free(1, ptr);
    if (freed != 0) return freed;
    freed = ResourceHeap_Free(2, ptr);
    if (freed != 0) return freed;
    return Mem_Free(ptr);
}
