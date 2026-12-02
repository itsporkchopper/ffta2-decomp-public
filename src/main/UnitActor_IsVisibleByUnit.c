#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern u32 UnitActor_IsVisible(u8 *);
u32 UnitActor_IsVisibleByUnit(u32 unit)
{
    u8 *unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor == 0) return 0;
    return UnitActor_IsVisible(unitActor);
}
