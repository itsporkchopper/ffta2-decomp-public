#include "types.h"
extern u32 UiObj_Create(s32 a, s32 b, void *c, void *d);
extern void UiWindow_HandleUnitGrowthResultMessage(void);
void UiWindow_CreateUnitGrowthResult(u32 a)
{
    struct { u32 x; u32 a; u32 y; } s;
    s.a = a;
    UiObj_Create(0, 0x9c, UiWindow_HandleUnitGrowthResultMessage, &s);
}
