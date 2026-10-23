#include "types.h"
extern u32 func_02093c3c(void);
extern void func_020cb968(u32, u32);
extern void func_020cba64(void);
s32 func_0209d780(u32 *o, u8 *p)
{
    u32 v = (u16)(p[2] | (p[3] << 8));
    if (v == 0) v = 1;
    if (v == 0xffff) v = func_02093c3c();
    if (v == 0xffff) return 0x10;
    func_020cb968(v, 7);
    o[7] = (u32)func_020cba64;
    return 0x15;
}
