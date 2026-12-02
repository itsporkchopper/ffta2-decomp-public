#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern void UnitActor_QueuePaletteOverrideUpdate(u8 *manager, u8 *actor);

void UnitActor_QueuePaletteOverrideUpdateByUnit(s32 unit)
{
    u8 *unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor == 0) return;
    UnitActor_QueuePaletteOverrideUpdate((u8 *)&Battle_GetContext()->actorManager, unitActor);
}
