#include "battle_slot.h"
extern u32 *Battle_GetUnitTable(void);
extern s32 Unit_IsKoStatusClear(u32 unit);
extern BattleSlot *Unit_GetProperty(u32 unit, s32 propertyId);
extern s32 Unit_FootprintContainsTile(u32 unit, u32 originX, u32 originY, u32 tileX, u32 tileY);
u32 Battle_FindUnitCoveringTile(u32 x, u32 y, s32 requireKoStatusClear)
{
    u32 *units = Battle_GetUnitTable();
    s32 unitIndex = 0;
    goto cond;
body:
    if (units[unitIndex] != 0) {
        if (requireKoStatusClear == 0 || Unit_IsKoStatusClear(units[unitIndex]) != 0) {
            BattleSlot *battleSlot = Unit_GetProperty(units[unitIndex], 1);
            if (Unit_FootprintContainsTile(units[unitIndex], battleSlot->tileX, battleSlot->tileY, x, y)) return units[unitIndex];
        }
    }
    unitIndex++;
cond:
    if (unitIndex < 0x12) goto body;
    return 0;
}
