#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern void UnitActor_BeginMovementPath(u8 *, u32, u32, u32);
void UnitActor_BeginMovementPathByUnit(u32 unit, u32 b, u32 movementCommands, u32 d)
{
    u8 *unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor == 0) return;
    UnitActor_BeginMovementPath(unitActor, b, movementCommands, d);
}
