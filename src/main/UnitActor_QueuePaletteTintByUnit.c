#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern void UnitActor_QueuePaletteTint(u8 *manager, u8 *actor, s32 stepCount, s32 tintStrength, s32 tintColor);

void UnitActor_QueuePaletteTintByUnit(s32 unit, s32 stepCount, s32 tintStrength, s32 tintColor)
{
    u8 *unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor == 0) return;
    UnitActor_QueuePaletteTint((u8 *)&Battle_GetContext()->actorManager, unitActor, stepCount, tintStrength, tintColor);
}
