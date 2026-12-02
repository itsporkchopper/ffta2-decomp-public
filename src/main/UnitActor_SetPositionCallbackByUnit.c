#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern void UnitActor_SetPositionCallback(void *, s32);
void UnitActor_SetPositionCallbackByUnit(s32 unit, s32 positionCallback)
{
    void *unitActor = UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unit);
    if (unitActor == 0) return;
    UnitActor_SetPositionCallback(unitActor, positionCallback);
}
