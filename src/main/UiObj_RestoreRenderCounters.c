#include "types.h"

extern struct { u32 savedIncrementingRenderCounter; u32 pad; u32 savedDecrementingRenderCounter; } data_02130f4c;

void UiObj_RestoreRenderCounters(u8 *object)
{
    u8 *renderContext;
    if (object == 0 || (renderContext = *(u8 **)(object + 0x44)) == 0) {
        return;
    }
    *(u32 *)(renderContext + 0x38) = data_02130f4c.savedIncrementingRenderCounter;
    *(u32 *)(renderContext + 0x34) = data_02130f4c.savedDecrementingRenderCounter;
}
