#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern void UnitActor_QueueAnimation(u8 *manager, u8 *actor, s32 animationId, s32 facing, s32 flags, s32 forceCacheCleanup, s32 prepend);

void UnitActor_QueueAnimationByUnit(s32 unit, s32 animationId, s32 facing, s32 flags, s32 forceCacheCleanup)
{
    u8 *unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor == 0) return;
    UnitActor_QueueAnimation((u8 *)&Battle_GetContext()->actorManager, unitActor, animationId, facing, flags, forceCacheCleanup, 0);
}
