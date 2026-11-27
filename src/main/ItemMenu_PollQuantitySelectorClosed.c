#include "types.h"
extern struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; void *quantitySelector; u8 pollCount; } gItemMenuControlStateStorage;
s32 ItemMenu_PollQuantitySelectorClosed(void)
{
    if (++gItemMenuControlStateStorage.pollCount > 1 && gItemMenuControlStateStorage.quantitySelector == 0) {
        return 1;
    }
    return 0;
}
