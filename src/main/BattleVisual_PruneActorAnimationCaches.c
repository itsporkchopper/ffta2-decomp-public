#include "battle_context.h"
#include "unit_actor.h"
extern BattleContext *Battle_GetContext(void);
extern s32 UnitActor_GetAnimationIdOrNone(u8 *actor);
extern void UnitActor_PruneAnimationCaches(u8 *manager, u8 *actor, s32 animationId);

void BattleVisual_PruneActorAnimationCaches(void)
{
    UnitActor *actor = Battle_GetContext()->actorManager.activeActorHead;
    goto cond;
body:
    {
        s32 animationId = UnitActor_GetAnimationIdOrNone((u8 *)actor);
        UnitActor_PruneAnimationCaches((u8 *)&Battle_GetContext()->actorManager, (u8 *)actor, animationId);
        actor = actor->next;
    }
cond:
    if (actor != 0) goto body;
}
