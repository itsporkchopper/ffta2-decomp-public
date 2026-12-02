#include "types.h"

typedef struct S {
    void *receiver;
    void (*completionCallback)(struct S *);
    u8 inUse;
    u8 submissionEnded;
    u8 pendingCount;
} S;

extern void UiResourceBatch_NotifyComplete(S *batch);
extern S *UiTexture_GetOrLoad(S *s, s32 name, s32 b, s32 c);

S *UiResourceBatch_RequestTexture(S *batch, s32 textureName, s32 b)
{
    if (batch == 0) {
        return 0;
    }
    batch->completionCallback = UiResourceBatch_NotifyComplete;
    batch->pendingCount++;
    return UiTexture_GetOrLoad(batch, textureName, b, 0);
}
