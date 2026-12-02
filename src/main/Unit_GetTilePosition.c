#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern u32 Unit_GetBattleSlotProperty(u32, u32);
extern void UnitActor_GetTilePosition(u8 *, u8 *, u8 *);
void Unit_GetTilePosition(u32 unit, u8 *tileXOut, u8 *tileYOut)
{
    u8 *unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor == 0) {
        *tileXOut = Unit_GetBattleSlotProperty(unit, 0x2e);
        *tileYOut = Unit_GetBattleSlotProperty(unit, 0x2f);
        return;
    }
    UnitActor_GetTilePosition(unitActor, tileXOut, tileYOut);
}
