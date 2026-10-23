#include "types.h"
extern u32 func_0205d828(u32);
extern void func_02064080(u32, u32, u32);
void func_02064058(u32 a, u32 b, u32 c)
{
    u32 r = func_0205d828(a);
    if (r == 0) return;
    func_02064080(a, r, c);
}
