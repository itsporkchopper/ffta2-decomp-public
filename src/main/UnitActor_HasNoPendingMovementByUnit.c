#include "battle_context.h"
#include "unit_actor.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);
u32 UnitActor_HasNoPendingMovementByUnit(u32 unit)
{
    UnitActor *unitActor = (UnitActor *)UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor == 0) return 1;
    return (unitActor->flags & 2) == 0;
}
