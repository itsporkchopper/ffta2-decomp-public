#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern u32 Unit_GetBattleSlotProperty(u32, u32);
extern void UnitActor_AnnotateMovementPath(u8 *, u32, u32, u32, u32);
u32 UnitActor_AnnotateMovementPathByUnit(u32 a, u32 b)
{
    u8 *r = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, a);
    u8 x, y;
    if (r == 0) return 0;
    x = Unit_GetBattleSlotProperty(a, 0x2e);
    y = Unit_GetBattleSlotProperty(a, 0x2f);
    UnitActor_AnnotateMovementPath(r, b, x, y, 1);
    return 1;
}
