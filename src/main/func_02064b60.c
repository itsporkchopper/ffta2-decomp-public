#include "types.h"
extern s32 func_020bb9e0(u32, u32, u32 *, u32);
extern u32 func_020b4e18(u32, u32);
extern void func_020b9e78(u32);
void func_02064b60(void)
{
    u32 buf[12];
    s32 n = func_020bb9e0(5, 0, buf, 0xc);
    s32 i = 0;
    goto cond;
body:
    func_020b9e78(func_020b4e18(buf[i], 1));
    i++;
cond:
    if (i < n) goto body;
}
