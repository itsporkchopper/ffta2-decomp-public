#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *, u32);

extern u32 func_0205e994(u8 *);
u32 func_0206d88c(u32 a)
{
    u8 *r = func_0205d828(func_020672ec() + 0x9db8, a);
    if (r == 0) return 0x7fff;
    return func_0205e994(r);
}
