#include "types.h"
#include "unit_actor.h"
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_GetUnit(u8 *actor);
extern void UnitActor_SyncBattleSlotDirectionAndPlacement(s32 unit);

void UnitActor_SyncAllBattleSlotDirectionsAndPlacements(void)
{
    UnitActor *unitActor = *(UnitActor **)(Battle_GetContext() + 0xc000 + 0x358);
    goto cond;
body:
    UnitActor_SyncBattleSlotDirectionAndPlacement(UnitActor_GetUnit((u8 *)unitActor));
    unitActor = unitActor->next;
cond:
    if (unitActor != 0) goto body;
}
