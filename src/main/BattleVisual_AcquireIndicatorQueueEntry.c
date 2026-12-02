#include "types.h"
typedef struct { u8 p[0x270]; struct { u8 p[8]; u32 inUseCount; u8 p2[0x14]; } e[0x20]; u8 p2[0x40]; u32 numericIndicatorQueue; u32 resourceIndicatorQueue; } IndicatorQueuePoolView;
extern void MI_CpuFill8(void *, u32, u32);
extern u32 List_Remove(u32, u32);
#pragma opt_strength_reduction off
void *BattleVisual_AcquireIndicatorQueueEntry(IndicatorQueuePoolView *displayContext)
{
    u32 i = 0;
    u32 recycledEntry;
    goto cond;
body:
    if (displayContext->e[i].inUseCount == 0) {
        void *freeEntry = &displayContext->e[i];
        MI_CpuFill8(freeEntry, 0, 0x20);
        return freeEntry;
    }
    i++;
cond:
    if (i < 0x20) goto body;
    recycledEntry = displayContext->resourceIndicatorQueue;
    if (recycledEntry != 0) {
        displayContext->resourceIndicatorQueue = List_Remove(recycledEntry, recycledEntry);
    } else {
        recycledEntry = displayContext->numericIndicatorQueue;
        displayContext->numericIndicatorQueue = List_Remove(recycledEntry, recycledEntry);
    }
    MI_CpuFill8((void *)recycledEntry, 0, 0x20);
    return (void *)recycledEntry;
}
