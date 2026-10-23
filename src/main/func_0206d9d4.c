#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *, u32);

extern void func_0205cca8(u8 *);
extern u32 func_02060844(u8 *);
u32 func_0206d9d4(u32 a)
{
    u8 *r = func_0205d828(func_020672ec() + 0x9db8, a);
    if (r == 0) return 0;
    func_0205cca8(r);
    return func_02060844(r);
}
