#include "types.h"
extern void func_02063fd0(u32 *, u32);
void func_02064028(u8 *p)
{
    u32 *n = *(u32 **)(p + 0x25a0);
    goto cond;
body:
    func_02063fd0(n, 0);
    n = (u32 *)n[0];
cond:
    if (n != 0) goto body;
}
