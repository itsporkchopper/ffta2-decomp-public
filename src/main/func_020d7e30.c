#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char data_0211dc3c[];
extern void UnitActor_SetVisible(void *, s32);
s32 func_020d7e30(void *s)
{
    s32 a, b;
    func_01ff9218(s, data_0211dc3c, &a, &b);
    UnitActor_SetVisible(UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a), b);
    return 2;
}
