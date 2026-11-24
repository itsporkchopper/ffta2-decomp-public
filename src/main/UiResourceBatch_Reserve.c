#include "types.h"

typedef struct UiResourceBatchView {
    void *receiver;
    u32 completionCallback;
    u8 inUse;
    u8 submissionEnded;
    u8 pendingCount;
    u8 fb;
} UiResourceBatchView;

extern UiResourceBatchView gUiResourceBatchPool[4];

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
