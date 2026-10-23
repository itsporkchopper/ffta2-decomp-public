#include "types.h"

extern void func_ov000_01fff110(void *p, u32 b);

u8 *func_02028370(u8 *a, u32 b)
{
    func_ov000_01fff110(a, b);
    func_ov000_01fff110(a + 0x10, b);
    func_ov000_01fff110(a + 0x20, b);
    return a + 0x80;
}
