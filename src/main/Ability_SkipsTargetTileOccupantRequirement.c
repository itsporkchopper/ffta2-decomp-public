#include "ability_data.h"

BOOL Ability_SkipsTargetTileOccupantRequirement(s32 abilityId)
{
    AbilityDataRecord *abilityData = AbilityData_GetRecord(abilityId);
    u32 areaKind;
    if (abilityData->flags.bits.flag19) goto yes;
    areaKind = abilityData->areaKind;
    if (areaKind != 2 && areaKind != 1 && areaKind != 6 && areaKind != 0x10 && areaKind != 0x11 && areaKind != 5 && areaKind != 9 && areaKind != 10 && areaKind != 11 && areaKind != 15 && areaKind != 4) goto no;
yes:
    return 1;
no:
    return 0;
}
