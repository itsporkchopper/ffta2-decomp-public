#include "types.h"
extern u32 Unit_GetBattleSlotProperty(u32 unit, s32 propertyId);
extern void *UnitActor_GetOrCreate(void *actorManager, u32 unit, s32 initialAnimationId, u32 initialFacing, s32 animationControlFlags);
void *UnitActor_GetOrCreateDefault(void *actorManager, u32 unit)
{
    return UnitActor_GetOrCreate(actorManager, unit, 0xff, Unit_GetBattleSlotProperty(unit, 0x30) & 0xff, 0x104);
}
