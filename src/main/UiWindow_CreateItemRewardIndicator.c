#include "types.h"
extern u32 UiObj_Create(s32 a, s32 b, void *c, void *d);
extern void UiWindow_HandleItemRewardIndicatorMessage(void);
void UiWindow_CreateItemRewardIndicator(u32 a)
{
    struct { u32 a; u32 f4; void *f8; u32 fc; } s;
    s.a = a;
    s.f8 = &s;
    UiObj_Create(0, 0x88, UiWindow_HandleItemRewardIndicatorMessage, &s.f4);
}
