#include "types.h"
typedef struct S { u32 frameHeap; u8 sectionList[1]; } S;
extern u32 NNS_FndAllocFromFrmHeapEx(u32 heap, u32 sizeBytes, s32 alignment);
extern void NnsSoundHeap_InitSection(void *section);
extern void NNS_FndAppendListObject(void *list, u32 n);
u32 NnsSoundHeap_CreateSection(S *heap)
{
    u32 section = NNS_FndAllocFromFrmHeapEx(heap->frameHeap, 0x14, 4);
    if (section == 0) return 0;
    NnsSoundHeap_InitSection((void *)section);
    NNS_FndAppendListObject(heap->sectionList, section);
    return 1;
}
