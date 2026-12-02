#include "types.h"
extern u32 Unit_CloneRecord(u32 src);
extern void Unit_PlaceInBattle(u32 unit, s32 tileX, s32 tileY, s32 direction);
extern u32 UnitActor_GetOrCreate(u32 actorManager, u32 unit, u32 initialAnimationId, u32 initialFacing, u32 animationControlFlags);
u32 UnitActor_CreateForClonedUnit(u32 actorManager, u32 sourceUnit, u32 initialAnimationId, u32 initialFacing, u32 animationControlFlags)
{
    u32 clonedUnit = Unit_CloneRecord(sourceUnit);
    Unit_PlaceInBattle(clonedUnit, 0xff, 0xff, 0);
    return UnitActor_GetOrCreate(actorManager, clonedUnit, initialAnimationId, initialFacing, animationControlFlags);
}
