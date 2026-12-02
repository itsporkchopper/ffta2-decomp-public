#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern u32 Unit_GetBattleSlotProperty(u32, u32);
extern void UnitActor_AnnotateMovementPath(u8 *, u32, u32, u32, u32);
u32 UnitActor_AnnotateMovementPathByUnit(u32 unit, u32 movementCommands)
{
    u8 *unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    u8 x, y;
    if (unitActor == 0) return 0;
    x = Unit_GetBattleSlotProperty(unit, 0x2e);
    y = Unit_GetBattleSlotProperty(unit, 0x2f);
    UnitActor_AnnotateMovementPath(unitActor, movementCommands, x, y, 1);
    return 1;
}
