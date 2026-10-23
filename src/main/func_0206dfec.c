#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *, u32);

void func_0206dfec(u32 a, u16 b)
{
    u8 *r = func_0205d828(func_020672ec() + 0x9db8, a);
    if (r != 0) {
        *(u16 *)(r + 0x5c) = b;
    }
}
