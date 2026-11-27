#include "types.h"
extern u32 UiObj_Create(s32 a, s32 b, void *c, void *d);
extern void UiWindow_HandleEntryUnitGrowthLayoutMessage(void);
void UiWindow_CreateEntryResultsLayoutChild(u32 a)
{
    struct { u32 a; u32 pad; void *p; u32 pad2; } s;
    s.a = a;
    s.p = &s;
    UiObj_Create(0, 0x80, UiWindow_HandleEntryUnitGrowthLayoutMessage, &s.pad);
}
