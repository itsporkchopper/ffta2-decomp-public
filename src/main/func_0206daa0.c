#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *, u32);

extern u32 func_020b5424(u32, u32);
extern void func_0205dac0(u8 *, u32, u32, u32, u32);
u32 func_0206daa0(u32 a, u32 b)
{
    u8 *r = func_0205d828(func_020672ec() + 0x9db8, a);
    u8 x, y;
    if (r == 0) return 0;
    x = func_020b5424(a, 0x2e);
    y = func_020b5424(a, 0x2f);
    func_0205dac0(r, b, x, y, 1);
    return 1;
}
