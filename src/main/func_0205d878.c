#include "types.h"
extern u32 Unit_GetProperty(void *a, s32 b);
void func_0205d878(void *o, void *p)
{
    u8 v;
    if (p == 0) v = 0; else v = Unit_GetProperty(p, 2);
    ((u8 *)Unit_GetProperty(o, 1))[0x21] = v;
}
