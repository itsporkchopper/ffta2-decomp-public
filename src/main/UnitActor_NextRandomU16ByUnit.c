#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u32 Rand_NextU32(s32 a);
extern void *UnitActor_FindByUnit(void *actorManager, s32 unit);
extern u16 UnitActor_NextRandomU16(void *actor);
u16 UnitActor_NextRandomU16ByUnit(s32 unit)
{
    void *unitActor;
    if (unit == 0 || Battle_GetContext() == 0) return Rand_NextU32(0);
    unitActor = UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unit);
    if (unitActor == 0) return Rand_NextU32(0);
    return UnitActor_NextRandomU16(unitActor);
}
