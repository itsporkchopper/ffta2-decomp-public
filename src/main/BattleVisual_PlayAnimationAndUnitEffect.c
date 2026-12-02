#include "battle_context.h"

typedef struct { u8 pad[0xc]; void (*wait)(u32 n); } TaskYieldPrefixView;

extern void UnitActor_QueueTurnByUnit(u32 unit, u32 facing, u32 n);
extern void UnitActor_QueueAnimationByUnit(u32 unit, u32 animationId, u32 facing, u32 z, u32 y);
extern u32 Unit_GetDirection(u32 unit);
extern BattleContext *Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(void *actorManager, u32 unit);
extern u32 Unit_GetProperty(u32 unit, u32 k);
extern u32 EfxCommon_CreateSingleTargetInstance(u32 unitSlotIndex);
extern BOOL Efx_IsHandleFinished(u32 handle);

void BattleVisual_PlayAnimationAndUnitEffect(u32 unit, u32 animationId, u32 direction, TaskYieldPrefixView *yieldTask)
{
    u32 effectHandle;
    if (direction != 0xff) {
        UnitActor_QueueTurnByUnit(unit, direction, 4);
        UnitActor_QueueAnimationByUnit(unit, animationId, direction, 0, 0);
    } else {
        UnitActor_QueueAnimationByUnit(unit, animationId, Unit_GetDirection(unit), 0, 0);
    }
    do {
        yieldTask->wait(1);
    } while (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, unit) == 0);
    effectHandle = EfxCommon_CreateSingleTargetInstance((u8)Unit_GetProperty(unit, 2));
    do {
        yieldTask->wait(1);
    } while (Efx_IsHandleFinished(effectHandle) == 0);
}
