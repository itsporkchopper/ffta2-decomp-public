#include "types.h"
typedef struct { u8 pad[0x26ad]; u8 recycledAnimationCachePreference : 1; } A;
extern u32 Mem_GetHeap6LargestAllocatableSize(void);
BOOL UnitActorManager_ShouldPreferRecycledAnimationCacheEntry(A *actorManager)
{
    if (actorManager->recycledAnimationCachePreference) return Mem_GetHeap6LargestAllocatableSize() < 0x14000;
    return 0;
}
