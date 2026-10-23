#include "types.h"
extern u32 func_0203a760(u32, u32);
extern void func_02009594(u32, u32, u32);
extern void func_0203a788(u32, u32, u32, void *);
extern s32 func_020ebd60();
u32 func_020ebe60(u32 a, u32 (*f)(void))
{
    u32 n = func_0203a760(a, 0x400);
    u32 r = f();
    func_02009594(r, 0, n);
    func_0203a788(r, a, 0x400, func_020ebd60);
    return r;
}
