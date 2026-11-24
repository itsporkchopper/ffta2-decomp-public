#include "types.h"
extern s32 func_021144c8(s32 a, s32 b);
extern s32 Mem_Free(s32 a);
s32 Mem_FreeAny(s32 ptr)
{
    s32 freed;
    freed = func_021144c8(0, ptr);
    if (freed != 0) return freed;
    freed = func_021144c8(3, ptr);
    if (freed != 0) return freed;
    freed = func_021144c8(1, ptr);
    if (freed != 0) return freed;
    freed = func_021144c8(2, ptr);
    if (freed != 0) return freed;
    return Mem_Free(ptr);
}
