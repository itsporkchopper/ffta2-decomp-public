#include "types.h"
extern struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; void *f18; u8 b1c; } data_02132410;
extern void UiObj_RequestDestroy(void *p);
void ItemMenu_RequestQuantitySelectorClose(void)
{
    data_02132410.b1c = 0;
    UiObj_RequestDestroy(data_02132410.f18);
}
