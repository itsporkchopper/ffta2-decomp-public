#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern void UnitActor_SetHideMark(u8 *unitActor, s32 hideMarked);
extern void UnitActor_SetVisible(u8 *actor, s32 visible);
extern void UnitActor_SetAlpha(u8 *actor, s32 alpha);

void UnitActor_ConfigureVisibilityAndAlphaByUnit(s32 unit, s32 hideMarked)
{
    u8 *unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor == 0) return;
    UnitActor_SetHideMark(unitActor, hideMarked);
    UnitActor_SetVisible(unitActor, hideMarked == 0);
    UnitActor_SetAlpha(unitActor, 0x1f);
}
