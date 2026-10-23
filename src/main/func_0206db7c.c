#include "types.h"
extern u8 *func_020672ec(void);
extern void func_0206dbec(void);
extern s32 func_020eca4c(u32, u32, u32, u32);
extern void func_020ecbb0(u8 *, s32, u32, u32);
void func_0206db7c(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f)
{
    s32 r;
    func_0206dbec();
    if (e != 0) {
        r = -1;
    } else {
        r = func_020eca4c(a, b, c, d);
    }
    {
        u8 *p = func_020672ec();
        func_020ecbb0(p + 0xc5e0, r, f, *(u32 *)(*(u8 **)(func_020672ec() + 0xc454) + 8));
    }
}
