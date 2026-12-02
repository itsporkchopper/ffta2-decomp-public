#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern void UnitActor_QueueScaledAnimationSwitch(u8 *manager, u8 *actor, s32 shrinking, s32 a3);

void UnitActor_QueueScaledAnimationSwitchByUnit(s32 unit, s32 shrinking, s32 c)
{
    u8 *actor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (actor == 0) return;
    UnitActor_QueueScaledAnimationSwitch((u8 *)&Battle_GetContext()->actorManager, actor, shrinking, c);
}
