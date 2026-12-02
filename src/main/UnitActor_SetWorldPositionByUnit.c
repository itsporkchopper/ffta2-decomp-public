#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern void UnitActor_SetWorldPosition(u8 *, u32, u32, u32);
void UnitActor_SetWorldPositionByUnit(u32 unit, u32 worldX, u32 worldHeight, u32 worldZ)
{
    u8 *unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor == 0) return;
    UnitActor_SetWorldPosition(unitActor, worldX, worldHeight, worldZ);
}
