#include "types.h"
extern u32 UiObj_Create(s32 a, s32 b, void *c, void *d);
extern void UiWindow_HandleEntryResultsListMessage(void);
void UiWindow_CreateEntryResultsList(u16 a, u32 b, u32 c)
{
    struct { u16 h0; u32 f4; u32 f8; u32 fc; void *f10; u32 f14; } s;
    s.h0 = a;
    s.f4 = b;
    s.f8 = c;
    s.f10 = &s;
    UiObj_Create(0, 0xe8, UiWindow_HandleEntryResultsListMessage, &s.fc);
}
