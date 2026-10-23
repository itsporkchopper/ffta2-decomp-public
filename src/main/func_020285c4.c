#include "types.h"

extern void func_ov000_01fff638(void *p, u32 b);

u8 *func_020285c4(u8 *a, u32 b)
{
    func_ov000_01fff638(a, b);
    func_ov000_01fff638(a + 0x34, b);
    func_ov000_01fff638(a + 0x68, b);
    return a + 0xac;
}
