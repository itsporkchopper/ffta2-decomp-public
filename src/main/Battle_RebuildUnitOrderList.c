#include "battle_context.h"

extern BattleContext *Battle_GetContext(void);
extern void Battle_BuildUnitOrder(u8 *orderedUnitsOut, s32 turnOffset, s32 outputCount, s32 applyToUnits, s32 excludedUnits, s32 excludedUnitCount, s32 firstReadinessCost);
extern void Battle_BuildUnitOrderWithDefaultCost(u8 *orderedUnitsOut, s32 turnOffset, s32 outputCount, s32 applyToUnits);

s32 Battle_RebuildUnitOrderList(u8 *unitActorManager, s32 flag)
{
    if (flag != 0) {
        if (Battle_GetContext()->currentUnit == 0) {
            Battle_BuildUnitOrder(unitActorManager + 0x25c8, 0, 1, 1, 0, 0, *(u16 *)(unitActorManager + 0x26ae));
        }
        Battle_BuildUnitOrderWithDefaultCost(unitActorManager + 0x25c8, 0, 0x18, 0);
    } else {
        Battle_BuildUnitOrder(unitActorManager + 0x25c8, 0, 0x18, 0, 0, 0, *(u16 *)(unitActorManager + 0x26ae));
    }
    if (*(s32 *)(unitActorManager + 0x25c8) == 0) return 0;
    return 1;
}
