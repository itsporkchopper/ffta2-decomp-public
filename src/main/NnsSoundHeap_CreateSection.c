#include "types.h"
typedef struct S { u32 frameHeap; u8 sectionList[1]; } S;
extern u32 NNS_FndAllocFromFrmHeapEx(u32 a, u32 b, u32 c);
extern void NnsSoundHeap_InitSection(void);
extern void NNS_FndAppendListObject(void *l, u32 n);
u32 NnsSoundHeap_CreateSection(S *heap)
{
    u32 section = NNS_FndAllocFromFrmHeapEx(heap->frameHeap, 0x14, 4);
    if (section == 0) return 0;
    NnsSoundHeap_InitSection();
    NNS_FndAppendListObject(heap->sectionList, section);
    return 1;
}
