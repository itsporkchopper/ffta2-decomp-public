#include "types.h"

extern void func_020285c4(void *self, s32 a);
extern void func_02029d68(void *p, s32 a);
extern void func_02028370(void *p, s32 a);
extern void Curve_RelocateChannelTables(void *p, s32 a);

void *func_02029574(u8 *self, s32 a)
{
    func_020285c4(self, a);
    func_02029d68(self + 0xac, a);
    func_02029d68(self + 0x130, a);
    func_02028370(self + 0x1b4, a);
    Curve_RelocateChannelTables(self + 0x234, a);
    return self + 0x244;
}
