#include "types.h"

extern struct { u32 savedIncrementingRenderCounter; u32 pad; u32 savedDecrementingRenderCounter; } gUiObjectPoolAndSavedRenderCounters;

void UiObj_RestoreRenderCounters(u8 *object)
{
    u8 *renderContext;
    if (object == 0 || (renderContext = *(u8 **)(object + 0x44)) == 0) {
        return;
    }
    *(u32 *)(renderContext + 0x38) = gUiObjectPoolAndSavedRenderCounters.savedIncrementingRenderCounter;
    *(u32 *)(renderContext + 0x34) = gUiObjectPoolAndSavedRenderCounters.savedDecrementingRenderCounter;
}
