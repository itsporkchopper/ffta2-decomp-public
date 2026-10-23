#include "types.h"
extern u32 func_0205d820(u32);
extern u32 func_020621f8(u32);
extern u32 func_020b5980(u32, u32);
extern void func_02062f00(u32, u32, u32);
extern void func_0206411c(u32, u32, u32, u32);
void func_02064080(u32 a, u32 b, u32 c)
{
    u32 r5, r4;
    r5 = func_020621f8(func_0205d820(b));
    r4 = func_020b5980(func_0205d820(b), 2);
    func_02062f00(func_0205d820(b), 1, 0);
    func_02062f00(func_0205d820(b), 2, 0);
    func_0206411c(a, b, c, 0);
    func_02062f00(func_0205d820(b), 1, r5);
    func_02062f00(func_0205d820(b), 2, r4);
}
