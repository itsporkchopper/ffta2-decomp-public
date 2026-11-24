#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern void UnitActor_SetColor(u8 *, u32);
void UnitActor_SetColorByUnit(u32 a, u32 b)
{
    u8 *r = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, a);
    if (r == 0) return;
    UnitActor_SetColor(r, b);
}
