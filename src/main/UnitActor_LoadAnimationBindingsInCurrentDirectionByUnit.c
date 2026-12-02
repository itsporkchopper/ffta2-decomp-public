#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern void UnitActor_PreloadAnimationBindingsInCurrentDirection(u8 *actorManager, u8 *actor, s32 animationId, s32 skipFrameGraphicsPreload, s32 useAuxiliaryGraphicsBuffer);

void UnitActor_LoadAnimationBindingsInCurrentDirectionByUnit(s32 unit, s32 animationId, s32 useAuxiliaryGraphicsBuffer)
{
    u8 *unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor == 0) return;
    UnitActor_PreloadAnimationBindingsInCurrentDirection((u8 *)&Battle_GetContext()->actorManager, unitActor, animationId, 0, useAuxiliaryGraphicsBuffer);
}
