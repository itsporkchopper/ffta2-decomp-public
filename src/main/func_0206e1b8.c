#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern void func_020642d8(u8 *a, u8 *b, s32 c, s32 d, s32 e);

void func_0206e1b8(s32 a, s32 b, s32 c, s32 d)
{
    u8 *h = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (h == 0) return;
    func_020642d8(Battle_GetContext() + 0x1b8 + 0x9c00, h, b, c, d);
}
