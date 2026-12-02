#include "types.h"

typedef struct S {
    void *receiver;
    void (*completionCallback)(struct S *);
    u8 inUse;
    u8 submissionEnded;
    u8 pendingCount;
} S;

extern void UiResourceBatch_NotifyComplete(S *batch);
extern S *UiDsl_RequestLoad(S *context, s32 resourceName, s32 b);

S *UiResourceBatch_RequestDsl(S *batch, s32 resourceName, s32 b)
{
    if (batch == 0) {
        return 0;
    }
    batch->completionCallback = UiResourceBatch_NotifyComplete;
    batch->pendingCount++;
    return UiDsl_RequestLoad(batch, resourceName, b);
}
