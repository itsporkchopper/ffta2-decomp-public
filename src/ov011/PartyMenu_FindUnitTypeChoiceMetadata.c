#include "unit_data.h"



UnitTypeRequirementRecord *PartyMenu_FindUnitTypeChoiceMetadata(u32 key) {
    s32 i = 0;
    goto cond;
body:
    {
        UnitTypeRequirementRecord *unitTypeRequirement = SystemData_GetUnitTypeRequirementRecord(i);
        if (unitTypeRequirement->unitType == key) {
            return unitTypeRequirement;
        }
        i++;
    }
cond:
    if (i < 0x42) goto body;
    return 0;
}
