#include "types.h"

extern void *Pool_AllocEntry(void *, u32);

void *Pool_AllocEntryThunk(void *p, u32 idx)
{
    return Pool_AllocEntry(p, idx);
}
