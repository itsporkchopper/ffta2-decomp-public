#include "types.h"

typedef struct UiResourceBatchView {
    void *receiver;
    u32 completionCallback;
    u8 inUse;
    u8 submissionEnded;
    u8 pendingCount;
} UiResourceBatchView;

void UiResourceBatch_EndSubmission(UiResourceBatchView *batch)
{
    if (batch == 0) {
        return;
    }
    batch->submissionEnded = 1;
    if (batch->pendingCount == 0) {
        batch->inUse = 0;
    }
}
