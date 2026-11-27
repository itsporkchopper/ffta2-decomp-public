#include "types.h"
typedef struct { u8 pad[0x26ad]; u8 f : 1; } A;
extern u32 Mem_GetHeap6LargestAllocatableSize(void);
BOOL UnitActorManager_ShouldPreferRecycledAnimationCacheEntry(A *o)
{
    if (o->f) return Mem_GetHeap6LargestAllocatableSize() < 0x14000;
    return 0;
}
