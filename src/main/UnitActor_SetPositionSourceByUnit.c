#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern void UnitActor_SetPositionSource(u8 *, u32);
void UnitActor_SetPositionSourceByUnit(u32 unit, u32 positionSource)
{
    UnitActor_SetPositionSource(UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit), positionSource);
}
