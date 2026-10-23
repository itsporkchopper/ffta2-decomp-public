#include "types.h"
extern u32 func_0209179c(u32);
extern void func_02042534(u32, u32, u32);
extern void func_02042460(u32, u32);
s32 func_0209d0e4(void *o, void *p)
{
    u32 r = func_0209179c(0);
    if (r != 0) {
        func_02042534(r, 0, 0x64);
        func_02042460(r, 0);
    }
    return 0x10;
}
