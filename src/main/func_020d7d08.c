#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char data_0211dc24[];
extern void UnitActor_SetAlpha(void *, u32);
s32 func_020d7d08(void *s)
{
    s32 a, b;
    func_01ff9218(s, data_0211dc24, &a, &b);
    UnitActor_SetAlpha(UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a), (u8)b);
    return 2;
}
