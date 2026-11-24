#include "types.h"
extern u8 *Battle_GetContext(void);
extern void func_01ff9218(void *, const void *, ...);
extern u32 UnitActor_FindUnitAtTile(u8 *, u8, u8);
extern const u8 data_0211c4ec[];
s32 func_02068b60(u8 *self)
{
    u32 a;
    u32 b;
    func_01ff9218(self, data_0211c4ec, &a, &b);
    *(u32 *)(self + 0x208) = UnitActor_FindUnitAtTile(Battle_GetContext() + 0x9db8, a, b);
    return 2;
}
