#include "types.h"
typedef struct C { u8 p0[8]; u32 sizeBytes; void (*callback)(void *, u32, u32, u32); u32 data1; u32 data2; } C;
typedef struct S { u32 frameHeap; u8 sectionList[1]; } S;
extern void *NNS_FndGetPrevListObject(void *l, void *c);
extern void NNS_FndRemoveListObject(void *l, void *c);
extern void NNS_FndFreeToFrmHeap(u32 a, u32 b);
extern void NnsSoundHeap_SynchronizeDisposal(void);
extern void NnsSoundHeap_CreateSection(S *s);
void NNS_SndHeapClear(S *heap)
{
    void *section;
    u32 calledCallback;
    C *block;
    calledCallback = 0;
    section = NNS_FndGetPrevListObject(heap->sectionList, 0);
    while (section != 0) {
        block = NNS_FndGetPrevListObject(section, 0);
        while (block != 0) {
            if (block->callback != 0) {
                block->callback((u8 *)block + 0x20, block->sizeBytes, block->data1, block->data2);
                calledCallback = 1;
            }
            block = NNS_FndGetPrevListObject(section, block);
        }
        NNS_FndRemoveListObject(heap->sectionList, section);
        section = NNS_FndGetPrevListObject(heap->sectionList, 0);
    }
    NNS_FndFreeToFrmHeap(heap->frameHeap, 3);
    if (calledCallback != 0) NnsSoundHeap_SynchronizeDisposal();
    NnsSoundHeap_CreateSection(heap);
}
