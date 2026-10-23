#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211ddec[];
extern void func_020a0798(u32);
extern void func_020904b4(s32);
s32 func_020d986c(void *s)
{
    s32 a;
    func_01ff9218(s, data_0211ddec, &a);
    func_020a0798((a != 0 ? 4 : 0) & 0xff);
    func_020904b4(0);
    return 2;
}
