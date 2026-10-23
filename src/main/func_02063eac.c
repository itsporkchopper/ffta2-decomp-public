#include "types.h"
extern s32 func_020bb9e0(u32, u32, u32 *, u32);
extern void func_02062f00(u32, u32, u32);
void func_02063eac(void)
{
    u32 buf[12];
    s32 n = func_020bb9e0(5, 0, buf, 0xc);
    s32 i = 0;
    goto cond;
body:
    func_02062f00(buf[i], 0xe, 0);
    i++;
cond:
    if (i < n) goto body;
}
