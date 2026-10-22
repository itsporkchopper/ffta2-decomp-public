#include "types.h"

extern void func_020833e0(void);
extern void func_020040c8(u32 a);
extern void func_02009458(u32 a, u32 b, u32 c);
extern void func_020045bc(void);

void func_0201d720(void)
{
    func_020833e0();
    func_020040c8(0x1ff);
    func_02009458(0, 0x6800000, 0xa4000);
    func_020045bc();
    func_02009458(0xc0, 0x7000000, 0x400);
    func_02009458(0, 0x5000000, 0x400);
    func_02009458(0xc0, 0x7000400, 0x400);
    func_02009458(0, 0x5000400, 0x400);
}
