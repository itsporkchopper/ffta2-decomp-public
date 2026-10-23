#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *, u32);

void func_0206dd28(u32 a, u8 b)
{
    u8 *r = func_0205d828(func_020672ec() + 0x9db8, a);
    if (r == 0) return;
    if ((*(u16 *)(r + 0xda) & 0x40) == 0) {
        r[0xef] = b;
    }
}
