#include "types.h"
extern void func_0202ba84(u8 *);
extern void Curve_RelocateVectorTables(u8 *, u32);
extern void func_ov000_01fff9fc(u8 *, u32);
u8 *func_020d0fa4(u8 *a, u32 b)
{
    func_0202ba84(a);
    Curve_RelocateVectorTables(a + 0x50, b);
    Curve_RelocateVectorTables(a + 0x84, b);
    func_ov000_01fff9fc(a + 0xb8, b);
    return a + 0x100;
}
