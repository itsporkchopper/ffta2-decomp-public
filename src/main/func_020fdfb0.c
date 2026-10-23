#include "types.h"
extern u32 func_020b1cfc(s32 a, s32 b, void *c, void *d);
extern void func_020fddb8(void);
void func_020fdfb0(u32 a)
{
    struct { u32 x; u32 a; u32 y; } s;
    s.a = a;
    func_020b1cfc(0, 0x9c, func_020fddb8, &s);
}
