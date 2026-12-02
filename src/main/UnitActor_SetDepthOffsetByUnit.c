#include "battle_context.h"
#include "unit_actor.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

void UnitActor_SetDepthOffsetByUnit(u32 unit, u16 depthOffset)
{
    UnitActor *unitActor = (UnitActor *)UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor != 0) {
        unitActor->depthOffset = depthOffset;
    }
}
