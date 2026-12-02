#include "types.h"
#include "unit_actor.h"
extern void UnitActor_GetBattleSlotPosition(void *n, u8 *tileXOut, u8 *tileYOut);
extern u32 UnitActor_GetUnit(void *n);
extern s32 Unit_FootprintContainsTile(u32 unit, u32 originX, u32 originY, u32 tileX, u32 tileY);
void *UnitActor_FindAtTile(UnitActorManager *actorManager, u32 tileX, u32 tileY)
{
    UnitActor *actor = actorManager->activeActorHead;
    u8 slotPosition[2];
    goto cond;
body:
    UnitActor_GetBattleSlotPosition(actor, &slotPosition[1], &slotPosition[0]);
    if (Unit_FootprintContainsTile(UnitActor_GetUnit(actor), slotPosition[1], slotPosition[0], tileX, tileY)) return actor;
    actor = actor->next;
cond:
    if (actor != 0) goto body;
    return 0;
}
