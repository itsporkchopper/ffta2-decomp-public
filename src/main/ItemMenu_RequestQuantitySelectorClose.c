#include "types.h"
extern struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; void *quantitySelector; u8 pollCount; } gItemMenuControlStateStorage;
extern void UiObj_RequestDestroy(void *object);
void ItemMenu_RequestQuantitySelectorClose(void)
{
    gItemMenuControlStateStorage.pollCount = 0;
    UiObj_RequestDestroy(gItemMenuControlStateStorage.quantitySelector);
}
