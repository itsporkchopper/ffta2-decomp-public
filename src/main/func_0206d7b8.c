#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *, u32);

extern void func_0205cddc(u8 *, u8 *);
extern void func_020baa44(u32);
void func_0206d7b8(u32 a)
{
    u8 *r = func_0205d828(func_020672ec() + 0x9db8, a);
    if (r == 0) return;
    func_0205cddc(func_020672ec() + 0x9db8, r);
    func_020baa44(a);
}
