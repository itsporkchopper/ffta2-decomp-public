#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern void UnitActor_Release(u8 *, u8 *);
extern void Unit_RemoveFromBattle(u32);
void UnitActor_ReleaseAndRemoveUnit(u32 unit)
{
    u8 *unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor == 0) return;
    UnitActor_Release((u8 *)&Battle_GetContext()->actorManager, unitActor);
    Unit_RemoveFromBattle(unit);
}
