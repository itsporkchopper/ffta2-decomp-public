#include "types.h"
#include "unit_actor.h"
extern u32 Unit_GetBattleSlotProperty(void *unit, s32 propertyId);
void UnitActor_GetBattleSlotPosition(UnitActor *actor, u8 *tileXOut, u8 *tileYOut)
{
    *tileXOut = Unit_GetBattleSlotProperty((void *)actor->unit, 0x2e);
    *tileYOut = Unit_GetBattleSlotProperty((void *)actor->unit, 0x2f);
}
