#include "battle_context.h"
#include "unit_actor.h"
extern BattleContext *Battle_GetContext(void);
extern void UnitActor_SetHideMark(u8 *unitActor, s32 hideMarked);
extern void UnitActor_SetVisible(u8 *actor, s32 visible);
extern void UnitActor_SetAlpha(u8 *actor, s32 alpha);

void UnitActorManager_ShowAllActorsOpaque(void)
{
    UnitActor *unitActor = Battle_GetContext()->actorManager.activeActorHead;
    goto cond;
body:
    UnitActor_SetHideMark((u8 *)unitActor, 0);
    UnitActor_SetVisible((u8 *)unitActor, 1);
    UnitActor_SetAlpha((u8 *)unitActor, 0x1f);
    unitActor = unitActor->next;
cond:
    if (unitActor != 0) goto body;
}
