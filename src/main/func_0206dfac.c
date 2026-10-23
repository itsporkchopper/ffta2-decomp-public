#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *, u32);

u32 func_0206dfac(u32 a, u16 *o)
{
    u8 *r = func_0205d828(func_020672ec() + 0x9db8, a);
    o[0] = *(u16 *)(r + 0x3c);
    o[1] = *(u16 *)(r + 0x3e);
    o[2] = *(u16 *)(r + 0x40);
    return 1;
}
