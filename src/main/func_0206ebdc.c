#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern s32 func_020b5424(s32 a, s32 b);
extern void func_0206e8f8(s32 a, s32 b, s32 c);
extern void func_0205cce4(u8 *a);

void func_0206ebdc(s32 a)
{
    u8 *h = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (h == 0) return;
    func_0206e8f8(a, (u8)func_020b5424(a, 0x30), 0);
    func_0205cce4(h);
}
