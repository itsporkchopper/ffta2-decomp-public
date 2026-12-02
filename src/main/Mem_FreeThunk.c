#include "types.h"

extern void Mem_Free(u32 ptr);

void Mem_FreeThunk(u32 ptr)
{
    Mem_Free(ptr);
}
