#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char data_0211dc74[];
extern void UnitActor_SetPivot(void *, s16, s16);
s32 func_020d8144(void *s)
{
    s32 a, b, c;
    func_01ff9218(s, data_0211dc74, &a, &b, &c);
    UnitActor_SetPivot(UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a), b, c);
    return 2;
}
