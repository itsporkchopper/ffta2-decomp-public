#include "types.h"
extern u32 UiObj_Create(s32 a, s32 b, void *c, void *d);
extern void func_020fce0c(void);
void UiWindow_CreateSegmentedTextRequest(u32 a, u32 b)
{
    struct { u32 x; u32 a; u32 b; } s;
    s.a = a;
    s.b = b;
    UiObj_Create(0, 0xe0, func_020fce0c, &s);
}
