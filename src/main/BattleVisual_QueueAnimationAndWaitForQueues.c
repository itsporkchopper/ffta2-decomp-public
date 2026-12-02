#include "battle_context.h"
typedef struct { u8 pad[0xc]; void (*wait)(s32); } TaskYieldPrefixView;
typedef struct { u8 pad[0xc000 + 0x90c]; TaskYieldPrefixView *taskContext; } TaskBattleContextPrefixView;
#include "battle_action.h"
#pragma opt_propagation off
static inline BOOL lt(BattleActionResult *a) { return a->actorStateAnimationId < 0xff; }
extern void UnitActor_QueueAnimationWaitByUnit(u32);
extern void UnitActor_QueueAnimationByUnit(u32, s32, s32, s32, s32);
extern BattleContext *Battle_GetContext(void);
extern s32 UnitActor_AreAllQueuesEmpty(s32);
void BattleVisual_QueueAnimationAndWaitForQueues(TaskBattleContextPrefixView *battleContext, BattleActionResult *actionContext)
{
    s32 queuesEmpty;
    if (lt(actionContext)) {
        UnitActor_QueueAnimationWaitByUnit(actionContext->actingUnit);
        UnitActor_QueueAnimationByUnit(actionContext->actingUnit, actionContext->actorStateAnimationId, actionContext->facingDirection, 2, 1);
    }
    do {
        battleContext->taskContext->wait(1);
        if (Battle_GetContext() == 0) {
            queuesEmpty = 1;
        } else {
            queuesEmpty = UnitActor_AreAllQueuesEmpty((s32)&Battle_GetContext()->actorManager);
        }
    } while (queuesEmpty == 0);
}
#pragma opt_propagation reset
