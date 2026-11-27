#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
extern void EfxElementResource_RelocateBaseChannels();
extern void Curve_RelocateVectorTables(void *, u32);
extern void func_ov000_01fff9fc(void *, u32);
extern void func_ov000_01ffee54(void *, u32);
extern void func_ov000_01fffa38(void *, u32);
u8 *func_020f018c(u8 *a, u32 b)
{
    s32 i;
    EfxElementResource_RelocateBaseChannels();
    Curve_RelocateVectorTables(a + 0x50, b);
    func_ov000_01fff9fc(a + 0x84, b);
    func_ov000_01ffee54(a + 0xc8, b);
    i = 0;
    goto c1;
b1: func_ov000_01ffee54(a + 0xd8 + i * 16, b);
    i++;
c1: if (i < 3) goto b1;
    i = 0;
    goto c2;
b2: func_ov000_01fffa38(a + 0x108 + i * 0xd8, b);
    i++;
c2: if (i < 2) goto b2;
    return a + 0x2bc;
}
