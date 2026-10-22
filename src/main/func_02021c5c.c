#include "types.h"

extern u32 func_02021668(u32, void *, u32, u32);
extern void func_020218a4(u32, u32);

u32 func_02021c5c(u32 a, ...)
{
    u32 r = func_02021668(1, &a, 1, 5);

    func_020218a4(r, 2);
    return r;
}
