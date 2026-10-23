#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *, u32);

extern u32 func_020b5424(u32, u32);
extern u32 func_02064d9c(u8 *);
u32 func_0206deac(u32 a)
{
    u8 *r = func_0205d828(func_020672ec() + 0x9db8, a);
    if (r == 0) {
        return (u8)func_020b5424(a, 0x30);
    }
    return func_02064d9c(r);
}
