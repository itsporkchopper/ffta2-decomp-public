#include "types.h"

typedef struct {
    u32 start;
    u32 end;
} Range;

extern void ExpHeap_GetAllocationRegion(Range *r, u8 *blk);
extern void *ExpHeap_RemoveBlock(void *l, u8 *blk);
extern u32 ExpHeap_RecycleRegion(void *l, Range *r);

u32 NNS_FndFreeToExpHeap(u8 *heap, u8 *memBlock)
{
    Range region;
    u8 *blockHeader = memBlock - 0x10;

    ExpHeap_GetAllocationRegion(&region, blockHeader);
    ExpHeap_RemoveBlock(heap + 0x2c, blockHeader);
    return ExpHeap_RecycleRegion(heap + 0x24, &region);
}
