#include "types.h"
extern s32 func_0209179c(u32);
extern void func_020a2a64(u32);
extern u32 func_02093c5c(void);
extern s32 func_0204222c(u32, const char *, u32, u32);
extern const char gEventSePakPath[];
extern void func_0209178c(u32, s32);
s32 func_0209d158(u32 *o, u32 p)
{
    s32 r;
    r = func_0209179c(1);
    p = ((u8 *)p)[2];
    if (r != 0) return 0x10;
    func_020a2a64(0xe);
    r = func_0204222c(func_02093c5c(), gEventSePakPath, p, 1);
    o[2] = 1;
    func_0209178c(1, r);
    return 0x25;
}
