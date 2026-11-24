#include "types.h"

extern void *Unit_FindFreeRecord(u32 n);
extern void Unit_InitRecord(void *u, u32 a);
extern void Unit_RerollDuplicateName(void *u, u32 a);
extern void Inventory_RegisterUnitEquipment(void *u, u32 a);
extern void Unit_AssignNumber(void *u);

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
