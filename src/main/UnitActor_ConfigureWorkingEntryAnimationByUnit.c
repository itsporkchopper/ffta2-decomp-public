#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u32 UnitActor_FindByUnit(u8 *actorManager, u32 unit);
extern u16 UnitActor_GetAnimationId(UnitActor *actor);
extern s32 MenuWidget_GetUnitPreviewAnimationId(s32 variant);
extern s32 Unit_IsTypeRange9DToA2(s32 a);
extern s32 UnitActor_GetWorkingEntryAnimationId(s32 a, s32 b);
extern void UnitActor_QueueAnimationByUnit(s32 unit, s32 animationId, s32 facing, s32 flags, s32 forceCacheCleanup);
extern void UnitActor_SetAnimationLooping(UnitActor *actor, s32 looping);
extern s32 UnitActor_PruneAnimationCaches(UnitActorManager *actorManager, UnitActor *actor, u32 animationId);

void UnitActor_ConfigureWorkingEntryAnimationByUnit(s32 unit, s32 b, s32 previewAnimationEnabled, s32 d)
{
    UnitActor *unitActor = (UnitActor *)UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    s32 currentAnimationId, want;
    if (unitActor == 0) return;
    currentAnimationId = UnitActor_GetAnimationId(unitActor);
    if (previewAnimationEnabled != 0) {
        want = MenuWidget_GetUnitPreviewAnimationId(b);
    } else {
        want = UnitActor_GetWorkingEntryAnimationId(b, Unit_IsTypeRange9DToA2(unit));
    }
    if (currentAnimationId != want) {
        u8 f = (previewAnimationEnabled != 0) ? 4 : 0;
        UnitActor_QueueAnimationByUnit(unit, want, 0, f, d);
        return;
    }
    UnitActor_SetAnimationLooping(unitActor, previewAnimationEnabled != 0);
    if (d == 0) return;
    UnitActor_PruneAnimationCaches(&Battle_GetContext()->actorManager, unitActor, currentAnimationId);
}
