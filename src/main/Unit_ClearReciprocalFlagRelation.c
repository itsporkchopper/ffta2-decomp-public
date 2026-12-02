#include "unit_data.h"
#include "battle_slot.h"

extern s32 Unit_GetProperty(s32 unit, s32 propertyId);
extern s32 Unit_TestFlag(s32 unit, s32 flagIndex);
extern s32 Unit_FindReciprocalFlagRelationPartner(s32 unit);
extern void Unit_SetFlag(s32 unit, s32 flagIndex, s32 flagValue);
extern u8 *Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);
extern s32 Unit_GetReciprocalFlagRelationPartner(s32 unit);

static inline s32 chk(s32 unit)
{
    return (Unit_GetProperty(unit, 8) & 0x20) != 0;
}

s32 Unit_ClearReciprocalFlagRelation(s32 unit)
{
    s32 reciprocalPartner;
    UnitFlagRecord *unitFlags;
    if (unit == 0) return 0;
    if (chk(unit)) return 0;
    reciprocalPartner = 0;
    if (Unit_TestFlag(unit, 0x13) != 0) {
        reciprocalPartner = Unit_FindReciprocalFlagRelationPartner(unit);
        if (reciprocalPartner != 0) ((BattleSlot *)Unit_GetProperty(reciprocalPartner, 1))->reciprocalFlagRelationPartner = 0;
        Unit_SetFlag(reciprocalPartner, 0x14, 0);
        unitFlags = SystemData_GetUnitFlagRecord(0x14);
        if (unitFlags->counterIndex != 0xff) Unit_GetBattleSlotProperty(reciprocalPartner, 0x40)[unitFlags->counterIndex] = 0;
        Unit_SetFlag(unit, 0x13, 0);
        unitFlags = SystemData_GetUnitFlagRecord(0x13);
        if (unitFlags->counterIndex != 0xff) Unit_GetBattleSlotProperty(unit, 0x40)[unitFlags->counterIndex] = 0;
    }
    if (Unit_TestFlag(unit, 0x14) != 0) {
        s32 recordedPartner = Unit_GetReciprocalFlagRelationPartner(unit);
        if (recordedPartner != 0) Unit_ClearReciprocalFlagRelation(recordedPartner);
    }
    return reciprocalPartner;
}
