#pragma opt_lifetimes off
#pragma opt_propagation off
#include "ability_data.h"

typedef struct { u32 a, b; } UnitDataGroupMaskView;

extern s32 UnitData_GetProperty(s32 templateIndex, s32 unitTypeIndex, s32 propertyId);
extern s32 Unit_GetDataProperty(s32 unit, s32 propertyId);
extern void AbilityGroup_CopyUnitMask(void *src, UnitDataGroupMaskView *dst);
extern s32 BitArray_Test(UnitDataGroupMaskView *p, s32 i);
extern s32 UnitType_TestAbilityGroupCompatibility(s32 unitDataGroupId, s32 templateId, s32 abilityGroupId);

s32 AbilityEntry_TestUnitCompatibility(s32 unit, s32 unitDataGroupId, s32 templateId, s32 unitType, s32 entryIndex, s32 *outInDefaultGroup)
{
    UnitDataGroupMaskView unitGroupMask;
    s32 targetEntryIndex;
    AbilityGroupData *groupRecord;
    s32 i;
    s32 flag;
    s32 defaultAbilityGroupId;
    u32 one;
    s32 j;
    UnitDataGroupMaskView *tp;

    one = 1;
    defaultAbilityGroupId = 0x60;
    if (unitDataGroupId == 0 || unitType == 0) {
        return 0;
    }
    flag = UnitData_GetProperty(0, unitType, 0x8a);
    if (unit != 0) {
        defaultAbilityGroupId = (u8)Unit_GetDataProperty(unit, 0x7a);
    }
    targetEntryIndex = entryIndex;
    i = one;
    tp = &unitGroupMask;
    goto cond;
body:
    if (defaultAbilityGroupId == 0x5e) {
        if (i != 0x5e) goto next;
    } else {
        if (i == 0x5e) goto next;
    }
    groupRecord = AbilityGroup_GetData(i);
    AbilityGroup_CopyUnitMask(groupRecord->groupMaskBytes, tp);
    if (BitArray_Test(tp, unitDataGroupId) == 0) goto next;
    if (flag != 0) {
        if (UnitType_TestAbilityGroupCompatibility(unitDataGroupId, templateId, (u8)i) == 0) goto next;
    }
    j = groupRecord->firstEntryIndex;
    goto jcond;
jbody:
    if (j == targetEntryIndex) {
        if (defaultAbilityGroupId == i) {
            if (outInDefaultGroup != 0) {
                *outInDefaultGroup = 1;
            }
        }
        return one;
    }
    j++;
jcond:
    if (j <= ((volatile AbilityGroupData *)groupRecord)->lastEntryIndex) goto jbody;
next:
    i++;
cond:
    if (i < 0x60) goto body;
    return 0;
}
