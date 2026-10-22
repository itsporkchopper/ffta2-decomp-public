#include "types.h"

extern u32 func_020241e0(u32, u32, u32);
extern void func_020f9bcc(u32);
extern void func_020f9bac(u32);

s32 func_020242f0(u32 a, u32 b)
{
    if ((s32)a >= 0x152 && (s32)a <= 0x152 + 0xc) {
        func_020f9bcc(2);
        func_020f9bac((u16)a);
        return -1;
    }
    return func_020241e0(3, a, b);
}
