#include "types.h"
extern struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; void *quantitySelector; u8 pollCount; } data_02132410;
extern void UiObj_RequestDestroy(void *p);
void ItemMenu_RequestQuantitySelectorClose(void)
{
    data_02132410.pollCount = 0;
    UiObj_RequestDestroy(data_02132410.quantitySelector);
}
