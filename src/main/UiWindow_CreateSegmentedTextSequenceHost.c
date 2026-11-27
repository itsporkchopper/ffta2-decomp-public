#include "types.h"
extern u32 UiObj_Create(s32 a, s32 b, void *c, void *d);
extern void UiWindow_HandleSegmentedTextSequenceHost(void);
void UiWindow_CreateSegmentedTextSequenceHost(u8 a, u32 b, u32 c)
{
    struct { u8 a; u32 c; u32 b; u32 t; void *p; u32 id; } s;
    s.c = c;
    s.a = a;
    s.b = b;
    s.p = &s;
    UiObj_Create(0, 0x128, UiWindow_HandleSegmentedTextSequenceHost, &s.t);
}
