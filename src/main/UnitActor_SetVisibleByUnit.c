#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern void UnitActor_SetVisible(u8 *actor, s32 visible);

void UnitActor_SetVisibleByUnit(s32 unit, s32 visible)
{
    u8 *h = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (h == 0) return;
    UnitActor_SetVisible(h, visible);
}
