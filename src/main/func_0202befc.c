#include "types.h"

extern void *EfxElementResource_RelocateBaseChannels(void *p, s32 a);
extern void func_ov000_01fff9fc(void *p, s32 a);
extern void Curve_RelocateVectorTables(void *p, s32 a);
extern void func_ov000_01ffee54(void *p, s32 a);
extern void *func_02036aac(s32 a, s32 b, s32 c);

void *func_0202befc(u8 *p, s32 a)
{
    EfxElementResource_RelocateBaseChannels(p, a);
    func_ov000_01fff9fc(p + 0x50, a);
    Curve_RelocateVectorTables(p + 0x94, a);
    Curve_RelocateVectorTables(p + 0xc8, a);
    func_ov000_01ffee54(p + 0xfc, a);
    func_ov000_01ffee54(p + 0x11c, a);
    *(void **)(p + 0x134) = func_02036aac(0, 0x50, p[0x130]);
    *(void **)(p + 0x138) = func_02036aac(0, 0x51, p[0x131]);
    if (p[0x4e] == 0) {
    } else if (p[0x4e] == 1) {
        Curve_RelocateVectorTables(p + 0x13c, a);
    }
    return p + 0x174;
}
