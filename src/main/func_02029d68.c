#include "types.h"
extern void func_ov000_01fff638(u8 *a, u32 b);
u8 *func_02029d68(u8 *a, u32 b)
{
    func_ov000_01fff638(a, b);
    return a + 0x84;
}
