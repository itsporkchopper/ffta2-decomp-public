#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern u32 Unit_GetBattleSlotProperty(u32, u32);
extern u32 UnitActor_GetDirection(u8 *);
u32 Unit_GetDirection(u32 unit)
{
    u8 *unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor == 0) {
        return (u8)Unit_GetBattleSlotProperty(unit, 0x30);
    }
    return UnitActor_GetDirection(unitActor);
}
