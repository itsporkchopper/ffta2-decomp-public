#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern void UnitActor_QueueAnimationPreload(u8 *manager, u8 *actor, s32 animationId);

void UnitActor_QueueAnimationPreloadByUnit(s32 unit, s32 animationId)
{
    u8 *unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor == 0) return;
    UnitActor_QueueAnimationPreload((u8 *)&Battle_GetContext()->actorManager, unitActor, animationId);
}
