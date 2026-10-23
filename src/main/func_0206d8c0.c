#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *, u32);

extern void func_0205e984(u8 *, u32);
void func_0206d8c0(u32 a, u32 b)
{
    u8 *r = func_0205d828(func_020672ec() + 0x9db8, a);
    if (r == 0) return;
    func_0205e984(r, b);
}
