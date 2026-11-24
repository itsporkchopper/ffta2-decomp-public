#include "types.h"

typedef struct {
    u32 a, b;
} E;
extern E *Mem_GetHeapEntry(u32 n);
extern u32 func_0201af68(u32 a, u32 b);

u32 Mem_GetLargestAllocatableSize(u32 a)
{
    return func_0201af68(Mem_GetHeapEntry(a)->b, 0x20);
}
