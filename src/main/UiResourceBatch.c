#include "types.h"

typedef struct UiResourceBatchView {
    void *receiver;
    u32 completionCallback;
    u8 inUse;
    u8 submissionEnded;
    u8 pendingCount;
} UiResourceBatchView;

UiResourceBatchView gUiResourceBatchPool[4];

extern void MI_CpuFill8(void *p, s32 v, s32 n);

void UiResourceBatch_InitPool(void)
{
    MI_CpuFill8(gUiResourceBatchPool, 0, 0x30);
}

extern void UiObj_SendReadyMessage(void *receiver, s32 a, s32 b);

void UiResourceBatch_NotifyComplete(UiResourceBatchView *batch)
{
    if (batch->submissionEnded == 0) {
        return;
    }
    UiObj_SendReadyMessage(batch->receiver, 0, 0);
    batch->inUse = 0;
}


UiResourceBatchView *UiResourceBatch_Reserve(void *receiver)
{
    UiResourceBatchView *batch = gUiResourceBatchPool;
    s32 i = 0;

    goto cond;
body:
    if (batch->inUse == 0) {
        batch->receiver = receiver;
        batch->completionCallback = 0;
        batch->inUse = 1;
        batch->submissionEnded = 0;
        batch->pendingCount = 0;
        return batch;
    }
    i++;
    batch++;
cond:
    if (i < 4) goto body;
    return 0;
}
