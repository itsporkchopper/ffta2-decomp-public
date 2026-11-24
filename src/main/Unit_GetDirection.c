#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern u32 Unit_GetBattleSlotProperty(u32, u32);
extern u32 UnitActor_GetDirection(u8 *);
u32 Unit_GetDirection(u32 a)
{
    u8 *r = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, a);
    if (r == 0) {
        return (u8)Unit_GetBattleSlotProperty(a, 0x30);
    }
    return UnitActor_GetDirection(r);
}
