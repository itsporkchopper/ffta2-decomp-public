#include "ability_data.h"
typedef struct { u32 w0; u32 w4; u32 abilityGroupId : 16; u32 hi : 16; } PartyMenuAbilityGroupRowView;
s32 PartyMenu_CompareAbilityGroupRows(PartyMenuAbilityGroupRowView *leftRow, PartyMenuAbilityGroupRowView *rightRow) {
    AbilityGroupData *leftGroupData = AbilityGroup_GetData(leftRow->abilityGroupId);
    AbilityGroupData *rightGroupData = AbilityGroup_GetData(rightRow->abilityGroupId);
    s32 sortOrderDifference = leftGroupData->sortOrder - rightGroupData->sortOrder;
    if (sortOrderDifference != 0) { return sortOrderDifference; }
    return leftRow->abilityGroupId - rightRow->abilityGroupId;
}
