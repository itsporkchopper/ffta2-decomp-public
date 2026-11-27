#include "types.h"
extern u32 UiObj_Create(s32 a, s32 b, void *c, void *d);
extern void UiWindow_HandleEntryUnitGrowthResultsMessage(void);
void UiWindow_CreateEntryUnitGrowthResultsWindow(u16 a, u16 b, u8 c, u8 d, u32 e, u32 f)
{
    struct { u16 h0; u16 h2; u8 b4; u8 b5; u16 pad; u32 f8 : 1; u32 pad8 : 31; u32 fc; u32 f10; void *f14; u32 f18; } s;
    s.h0 = a;
    s.h2 = b;
    s.b4 = c;
    s.b5 = d;
    s.f8 = e;
    s.fc = f;
    s.f14 = &s;
    UiObj_Create(0, 0xb4, UiWindow_HandleEntryUnitGrowthResultsMessage, &s.f10);
}
