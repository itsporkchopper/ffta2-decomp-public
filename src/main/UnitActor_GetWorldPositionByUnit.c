#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern void UnitActor_GetWorldPosition(u8 *, u32, u32, u32);
void UnitActor_GetWorldPositionByUnit(u32 unit, u32 worldXOut, u32 worldHeightOut, u32 worldZOut)
{
    u8 *unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor == 0) return;
    UnitActor_GetWorldPosition(unitActor, worldXOut, worldHeightOut, worldZOut);
}
