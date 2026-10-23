#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *, u32);
u32 func_0206da64(u32 a)
{
    u8 *r = func_0205d828(func_020672ec() + 0x9db8, a);
    if (r == 0) return 1;
    return (*(u16 *)(r + 0xda) & 2) == 0;
}
