#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern void UnitActor_QueueFade(u8 *manager, u8 *actor, s32 stepCount, s32 fadeOut);

void UnitActor_QueueFadeByUnit(s32 unit, s32 stepCount, s32 fadeOut)
{
    u8 *unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor == 0) return;
    UnitActor_QueueFade((u8 *)&Battle_GetContext()->actorManager, unitActor, stepCount, fadeOut);
}
