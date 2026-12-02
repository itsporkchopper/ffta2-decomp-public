#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u32 UnitActor_CreateForClonedUnit(u32 actorManager, u32 sourceUnit, u32 initialAnimationId, u32 initialFacing, u32 animationControlFlags);
extern u32 UnitActor_GetUnit(UnitActor *actor);
s32 Battle_CloneUnitWithActor(s32 sourceUnit, s32 initialAnimationId, s32 initialFacing, s32 animationControlFlags)
{
    UnitActor *actor = (UnitActor *)UnitActor_CreateForClonedUnit(
        (u32)&Battle_GetContext()->actorManager, sourceUnit, initialAnimationId, initialFacing, animationControlFlags);
    if (actor == 0) return 0;
    return UnitActor_GetUnit(actor);
}
