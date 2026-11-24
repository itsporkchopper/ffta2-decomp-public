#include "types.h"

typedef struct UiResourceBatchView {
    void *receiver;
    u32 completionCallback;
    u8 inUse;
    u8 submissionEnded;
    u8 pendingCount;
} UiResourceBatchView;

extern void UiObj_SendReadyMessage(void *p, s32 a, s32 b);

void UiResourceBatch_NotifyComplete(UiResourceBatchView *batch)
{
    if (batch->submissionEnded == 0) {
        return;
    }
    UiObj_SendReadyMessage(batch->receiver, 0, 0);
    batch->inUse = 0;
}
