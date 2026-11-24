#include "types.h"

typedef struct Blk {
    u16 signature;
    u16 attribute;
    u32 blockSize;
    struct Blk *prev;
    struct Blk *next;
} Blk;

typedef struct {
    u8 pad[0x24];
    Blk *freeListHead;
} Heap;

extern u32 abs(u32 x);

u32 NNS_FndGetAllocatableSizeForExpHeapEx(Heap *heap, u32 alignment)
{
 u32 alignmentAbs;
 u32 maxSize;
 u32 minPadding;
 Blk *freeBlock;
 u32 alignmentMask;
 alignmentAbs = abs(alignment);
 maxSize = 0;
 minPadding = maxSize - 1;
 freeBlock = heap->freeListHead;
 if (freeBlock != 0) {
  alignmentMask = alignmentAbs - 1;
  do {
   u32 blockStart = (u32)freeBlock + 0x10;
   u32 alignedStart = (alignmentMask + blockStart) & ~alignmentMask;
   u32 blockEnd = freeBlock->blockSize + blockStart;
   if (alignedStart < blockEnd) {
    u32 availableSize = blockEnd - alignedStart;
    u32 padding = alignedStart - blockStart;
    if (maxSize < availableSize || (maxSize == availableSize && minPadding > padding)) { maxSize = availableSize; minPadding = padding; }
   }
   freeBlock = freeBlock->next;
  } while (freeBlock != 0);
 }
 return maxSize;
}
