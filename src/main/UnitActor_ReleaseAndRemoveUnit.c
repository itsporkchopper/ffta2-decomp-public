#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern void UnitActor_Release(u8 *, u8 *);
extern void Unit_RemoveFromBattle(u32);
void UnitActor_ReleaseAndRemoveUnit(u32 a)
{
    u8 *r = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, a);
    if (r == 0) return;
    UnitActor_Release(Battle_GetContext() + 0x9db8, r);
    Unit_RemoveFromBattle(a);
}
