#include "types.h"
extern u32 UiObj_Create(s32 a, s32 b, void *c, void *d);
extern void func_020fe83c(void);
void func_020fe9a4(u32 a)
{
    struct { u32 a; u32 f4; void *f8; u32 fc; } s;
    s.a = a;
    s.f8 = &s;
    UiObj_Create(0, 0x88, func_020fe83c, &s.f4);
}
