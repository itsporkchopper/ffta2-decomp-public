#include "types.h"

typedef struct { u8 pad[8]; u32 workBuffer; } SystemWorkBufferView;
extern SystemWorkBufferView gSystemAgbCartridgeCompatibilityFlag;

u32 SaveMenu_GetWorkBuffer(void)
{
    return gSystemAgbCartridgeCompatibilityFlag.workBuffer;
}
