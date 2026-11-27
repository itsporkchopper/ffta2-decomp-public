#include "types.h"
extern u32 UiObj_Create(s32 a, s32 b, void *c, void *d);
extern void UiWindow_HandleItemRewardRowMessage(void);
void UiWindow_CreateItemRewardRow(u8 a, u16 b, u32 c, u32 d)
{
    struct { u8 b0; u16 h2; u32 f4; u32 f8; u32 fc; void *f10; u32 f14; } s;
    s.b0 = a;
    s.h2 = b;
    s.f4 = c;
    s.f8 = d;
    s.f10 = &s;
    UiObj_Create(0, 0x110, UiWindow_HandleItemRewardRowMessage, &s.fc);
}
