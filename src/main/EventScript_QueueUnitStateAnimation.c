#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u32 Unit_GetProperty(u32, u32);
extern void UnitActor_QueueStateAnimationByUnit();
static inline BOOL z6(u32 unit) { return Unit_GetProperty(unit, 6) == 0; }
u32 EventScript_QueueUnitStateAnimation(u32 unit, u32 stateAnimationMode)
{
    if (!z6(unit)) UnitActor_QueueStateAnimationByUnit((u8 *)&Battle_GetContext()->actorManager, unit, stateAnimationMode);
    return unit;
}
