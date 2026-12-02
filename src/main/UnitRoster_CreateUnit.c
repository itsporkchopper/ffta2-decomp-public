#include "types.h"

extern void *Unit_FindFreeRecord(u32 n);
extern void Unit_InitRecord(void *unit, u32 config);
extern void Unit_RerollDuplicateName(void *unit, u32 includeBattleUnits);
extern void Inventory_RegisterUnitEquipment(void *unit, u32 registerEquipment);
extern void Unit_AssignNumber(void *unit);

void *UnitRoster_CreateUnit(u32 config)
{
    void *unit;

    unit = Unit_FindFreeRecord(0);
    if (unit == 0) return 0;
    Unit_InitRecord(unit, config);
    Unit_RerollDuplicateName(unit, 0);
    Inventory_RegisterUnitEquipment(unit, 1);
    Unit_AssignNumber(unit);
    return unit;
}
