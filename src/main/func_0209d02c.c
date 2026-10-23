#include "types.h"
extern s32 func_0209179c(u32);
extern u8 *func_020bcb88(void);
extern void func_020a2a64(u32);
extern s32 func_02098ea4(u32);
extern void func_0209178c(u32, s32);
extern void func_02091b60(u32);
s32 func_0209d02c(u32 *o, u32 p)
{
    s32 r4;
    u8 *g;
    s32 t;
    r4 = func_0209179c(0);
    p = ((u8 *)p)[2];
    g = func_020bcb88();
    if (r4 != 0) return 0x10;
    if (p == 0xff) p = g[0xe];
    if (p == 0x11) func_020a2a64(7);
    t = func_02098ea4(p);
    if (t == 0) return 0x10;
    o[2] = 0;
    func_0209178c(0, t);
    func_02091b60(p);
    return 0x25;
}
