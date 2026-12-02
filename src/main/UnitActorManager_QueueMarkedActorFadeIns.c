#include "types.h"
#include "unit_actor.h"

extern s32 UnitActor_IsHideMarked(UnitActor *);
extern void *UnitActor_GetUnit(UnitActor *);
extern s32 Unit_TestFlag(void *, s32);
extern void UnitActor_SetAlpha(UnitActor *, s32);
extern void UnitActor_SetVisible(UnitActor *, s32);
extern void UnitActor_SetHideMark(UnitActor *, s32);
extern void UnitActor_QueueFade(UnitActorManager *, UnitActor *, s32, s32);

void UnitActorManager_QueueMarkedActorFadeIns(UnitActorManager *actorManager)
{
    s32 z = 0;
    UnitActor *unitActor = actorManager->activeActorHead;
    goto lc;
lb:
    if (UnitActor_IsHideMarked(unitActor) != 0 && Unit_TestFlag(UnitActor_GetUnit(unitActor), 0xe) == 0) {
        UnitActor_SetAlpha(unitActor, z);
        UnitActor_SetVisible(unitActor, 1);
        UnitActor_SetHideMark(unitActor, 0);
        UnitActor_QueueFade(actorManager, unitActor, 0x10, 0);
    }
    unitActor = unitActor->next;
lc:
    if (unitActor != 0) goto lb;
}
