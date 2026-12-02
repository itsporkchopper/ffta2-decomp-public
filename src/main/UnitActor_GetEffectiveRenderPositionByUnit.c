#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern void UnitActor_GetEffectiveRenderPosition(u8 *, u32);
void UnitActor_GetEffectiveRenderPositionByUnit(u32 unit, u32 projectedPositionOut)
{
    UnitActor_GetEffectiveRenderPosition(UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit), projectedPositionOut);
}
