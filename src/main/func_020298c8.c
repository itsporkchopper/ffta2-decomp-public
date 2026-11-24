#include "types.h"
extern void func_020285c4(u8 *a);
extern void func_02029d68(u8 *a, u32 b);
extern void func_02028370(u8 *a, u32 b);
extern void Curve_RelocateChannelTables(u8 *a, u32 b);
u8 *func_020298c8(u8 *self, u32 x)
{
    func_020285c4(self);
    func_02029d68(self + 0xac, x);
    func_02029d68(self + 0x130, x);
    func_02028370(self + 0x1b4, x);
    func_02028370(self + 0x234, x);
    Curve_RelocateChannelTables(self + 0x2b4, x);
    return self + 0x2c4;
}
