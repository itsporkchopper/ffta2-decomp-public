#include "types.h"
extern u8 *func_020672ec(void);
extern u32 func_0201eb88(s32 a);
extern void *func_0205d828(void *p, s32 a);
extern u16 func_0205e950(void *p);
u16 func_0206f1a0(s32 a)
{
    void *h;
    if (a == 0 || func_020672ec() == 0) return func_0201eb88(0);
    h = func_0205d828(func_020672ec() + 0x9db8, a);
    if (h == 0) return func_0201eb88(0);
    return func_0205e950(h);
}
