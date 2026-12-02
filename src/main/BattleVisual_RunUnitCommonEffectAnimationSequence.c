#include "battle_context.h"
typedef struct { u8 p[0xc]; void (*wait)(u32); } TaskYieldPrefixView;
extern u32 Unit_GetDirection(u32 unit);
extern void UnitActor_QueueAnimationByUnit(u32 unit, u32 animationId, u32 facing, u32 flags, u32 forceCacheCleanup);
extern BattleContext *Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *actorManager, u32 unit);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern u32 EfxCommon_CreateSingleTargetInstance(u32 unitSlotIndex);
extern BOOL Efx_IsHandleFinished(u32 handle);
void BattleVisual_RunUnitCommonEffectAnimationSequence(u32 unit, TaskYieldPrefixView *yieldContext)
{
    u32 effectHandle;
    UnitActor_QueueAnimationByUnit(unit, 2, Unit_GetDirection(unit), 0, 0);
    goto c1;
l1: yieldContext->wait(1);
c1: if (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, unit) == 0) goto l1;
    yieldContext->wait(0x10);
    effectHandle = EfxCommon_CreateSingleTargetInstance((u8)Unit_GetProperty(unit, 2));
    UnitActor_QueueAnimationByUnit(unit, 3, Unit_GetDirection(unit), 0, 0);
    goto c2;
l2: yieldContext->wait(1);
c2: if (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, unit) == 0) goto l2;
    yieldContext->wait(6);
l3: yieldContext->wait(1);
    if (Efx_IsHandleFinished(effectHandle) == 0) goto l3;
}
