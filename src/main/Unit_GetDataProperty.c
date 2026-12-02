#include "unit.h"

extern BOOL Unit_HasResettableType(void *unit);
extern s32 UnitData_GetProperty(u32 templateIndex, u32 unitTypeIndex, s32 propertyId);

s32 Unit_GetDataProperty(Unit *unit, s32 propertyId)
{
    u32 templateId;

    if (unit == 0) {
        return 0;
    }
    templateId = unit->templateId;
    if (Unit_HasResettableType(unit) != 0) {
        switch (propertyId) {
        case 0x53: case 0x54: case 0x55: case 0x56: case 0x57: case 0x58:
        case 0xb3: case 0xb4:
            templateId = 0;
            break;
        }
    }
    return UnitData_GetProperty(templateId, unit->unitType, propertyId);
}
