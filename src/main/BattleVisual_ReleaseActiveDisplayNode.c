#include "types.h"
typedef struct Q { struct Q *next, *prev; s32 referenceCount, fc, f10; u8 pad14[0x15]; u8 displayResourceId; u8 pad2a[2]; s32 paletteHeapAddress; } Q;
typedef struct { u8 p[0x6ac]; Q *activeDisplayHead; u8 p1[8]; Q *resourceEntryHead; } BattleDisplayResourceReleaseStateView;
extern void Mem_Free(s32);
extern Q *List_Remove(Q *, Q *);
extern Q *List_FindByKey(Q *, u32);
extern u32 Heap_FreeById(s32, s32 *);
void BattleVisual_ReleaseActiveDisplayNode(BattleDisplayResourceReleaseStateView *displayContext, Q *activeDisplayAddress)
{
    Q *resourceEntry;
    Mem_Free(activeDisplayAddress->f10);
    activeDisplayAddress->f10 = 0;
    if (activeDisplayAddress->fc >= 2 && displayContext->resourceEntryHead != 0) {
        resourceEntry = List_FindByKey(displayContext->resourceEntryHead, activeDisplayAddress->displayResourceId);
        if (resourceEntry != 0) {
            resourceEntry->referenceCount = resourceEntry->referenceCount - 1;
            if (resourceEntry->referenceCount <= 0) {
                displayContext->resourceEntryHead = List_Remove(displayContext->resourceEntryHead, resourceEntry);
                resourceEntry->referenceCount = 0;
                Heap_FreeById(8, &resourceEntry->f10);
            }
        }
    }
    displayContext->activeDisplayHead = List_Remove(displayContext->activeDisplayHead, activeDisplayAddress);
    if (activeDisplayAddress->paletteHeapAddress == -1) return;
    Heap_FreeById(9, &activeDisplayAddress->paletteHeapAddress);
}
