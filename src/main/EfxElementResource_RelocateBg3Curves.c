#include "types.h"

extern void EfxElementResource_RelocateBaseChannels(void);
extern void func_ov000_01fff9fc(void *p, void *q);
extern void Curve_RelocateVectorTables(void *p, void *q);
extern void func_ov000_01ffee54(void *p, void *q);
extern void *func_02036aac(s32 a, s32 b, u32 c);

void *EfxElementResource_RelocateBg3Curves(u8 *s, void *q)
{
    EfxElementResource_RelocateBaseChannels();
    func_ov000_01fff9fc(s + 0x50, q);
    Curve_RelocateVectorTables(s + 0x94, q);
    Curve_RelocateVectorTables(s + 0xc8, q);
    Curve_RelocateVectorTables(s + 0xfc, q);
    func_ov000_01ffee54(s + 0x130, q);
    func_ov000_01ffee54(s + 0x140, q);
    *(void **)(s + 0x154) = func_02036aac(0, 0x5d, s[0x150]);
    return s + 0x158;
}
