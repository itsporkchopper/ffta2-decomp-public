#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern void func_0205b070(u8 *a, u8 *b, s32 c, s32 d, s32 e, s32 f, s32 g);

void func_0206e814(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    u8 *h = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (h == 0) return;
    func_0205b070(Battle_GetContext() + 0x1b8 + 0x9c00, h, b, c, 0, d, e);
}
