#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern void UnitActor_QueueSoundEffect(u8 *manager, u8 *actor, s32 soundEffectId, s32 delaySteps);

void UnitActor_QueueStateChangeSoundEffectByUnit(s32 unit, s32 soundEffectId, s32 delaySteps)
{
    u8 *unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor == 0) return;
    UnitActor_QueueSoundEffect((u8 *)&Battle_GetContext()->actorManager, unitActor, soundEffectId, delaySteps);
}
