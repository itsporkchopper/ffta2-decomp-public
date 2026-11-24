#include "types.h"
extern void *UiObj_Create(s32, s32, void *, void *);
extern s32 func_020f6d58();
void *func_020f7054(u8 a, u32 b, u32 c)
{
    struct { u32 pad; void *p; u32 pad2; } t;
    struct { u8 a; u32 b; u32 c; } s;
    s.a = a;
    s.b = b;
    s.c = c;
    t.p = &s;
    return UiObj_Create(0, 0x94, func_020f6d58, &t);
}
