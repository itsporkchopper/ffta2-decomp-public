#include "types.h"
typedef struct SoundHeapBlock { u8 p0[8]; u32 sizeBytes; u32 callback; u32 data1; u32 data2; } SoundHeapBlock;
typedef struct SoundHeapView { u32 frameHeap; u8 sectionList[1]; } SoundHeapView;
extern SoundHeapBlock *NNS_FndAllocFromFrmHeapEx(u32 heap, u32 sizeBytes, u32 alignment);
extern void *NNS_FndGetPrevListObject(void *l, void *obj);
extern void NNS_FndAppendListObject(void *list, void *obj);
u8 *NNS_SndHeapAlloc(SoundHeapView *heap, u32 sizeBytes, u32 callback, u32 data1, u32 data2)
{
    SoundHeapBlock *block = NNS_FndAllocFromFrmHeapEx(heap->frameHeap, ((sizeBytes + 0x1f) & ~0x1f) + 0x20, 0x20);
    void *section;
    if (block == 0) return 0;
    section = NNS_FndGetPrevListObject(heap->sectionList, 0);
    block->sizeBytes = sizeBytes;
    block->callback = callback;
    block->data1 = data1;
    block->data2 = data2;
    NNS_FndAppendListObject(section, block);
    return (u8 *)block + 0x20;
}
