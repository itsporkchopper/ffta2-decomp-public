#include "types.h"
extern u32 UiObj_Create(s32 a, s32 b, void *c, void *d);
extern void UiWindow_HandleEntryResultsMessageChild(void);
void UiWindow_CreateEntryResultsMessageChild(u32 a)
{
    struct { u32 a; u32 f4; void *f8; u32 fc; } s;
    s.a = a;
    s.f8 = &s;
    UiObj_Create(0, 0x80, UiWindow_HandleEntryResultsMessageChild, &s.f4);
}
