#include "types.h"
typedef struct SoundHeapBlock { u8 p0[8]; u32 sizeBytes; void (*callback)(void *, u32, u32, u32); u32 data1; u32 data2; } SoundHeapBlock;
typedef struct SoundHeapView { u32 frameHeap; u8 sectionList[1]; } SoundHeapView;
extern void *NNS_FndGetPrevListObject(void *l, void *obj);
extern void NNS_FndRemoveListObject(void *list, void *obj);
extern void NNS_FndFreeToFrmHeap(u32 heap, u32 mode);
extern void NnsSoundHeap_SynchronizeDisposal(void);
extern void NnsSoundHeap_CreateSection(SoundHeapView *heap);
void NNS_SndHeapClear(SoundHeapView *heap)
{
    void *section;
    u32 calledCallback;
    SoundHeapBlock *block;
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
