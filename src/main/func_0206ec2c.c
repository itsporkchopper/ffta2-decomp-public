#include "types.h"
extern u8 *func_020672ec(void);
extern s32 func_0205d820(u8 *a);
extern void func_0206ebdc(s32 a);

void func_0206ec2c(void)
{
    u8 *p = *(u8 **)(func_020672ec() + 0xc000 + 0x358);
    goto cond;
body:
    func_0206ebdc(func_0205d820(p));
    p = *(u8 **)p;
cond:
    if (p != 0) goto body;
}
